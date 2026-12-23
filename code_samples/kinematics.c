/*This code sample is for inverce kinematics only. Bc we bought cheap Chinese
 * servomotors, I had to calibrate each servo("bruteforce" PWM logic "1" lenght)
 * for -90, 0 +90 degrees, so there we have tables to assosiate servo with
 * these measurements. If u have questions about legs or magic corrective angle,
 * pls check out 3d models in separate dir "hardware". Also there u can find my
 * custom PCB for mounting components, but pls READ README.md before!
 */
#include <stdio.h>
#include <stdbool.h>
#include <math.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/i2c_master.h"
#include "esp_log.h"
#include "pca9685.h"

#define I2C_SDA_GPIO GPIO_NUM_21
#define I2C_SCL_GPIO GPIO_NUM_22
#define I2C_HOST     I2C_NUM_0

#define MAX_RANGE 180.0f
#define MIN_ANGLE_INDEX     0
#define NEUTRAL_ANGLE_INDEX 1
#define MAX_ANGLE_INDEX     2

#define LENGTH_COXA               4.0f
#define LENGTH_MID                10.5f
#define LENGTH_FEET               20.5f
#define CORP_HEXAGONE_SIDE_LENGTH 13.0f
#define NORMAL_LEG_LENGTH         11.0f
#define FULL_NORMAL_LENGTH        (CORP_HEXAGONE_SIDE_LENGTH + NORMAL_LEG_LENGTH + LENGTH_COXA)

#define COS_60 0.5f
#define COS_30 0.8660254f

#define GAMMA 0
#define ALPHA 1
#define BETA  2

#define BROKEN_LEG         2
#define BODY_SHIFT_X       0.0f
#define BODY_SHIFT_Y       0.0f
#define DRIFT_COMP_X      -1.0f

#define STAND_HEIGHT_CM    18.0f
#define ALPHA_MAX_DEG      45.0f
#define STAND_STEPS        10
#define WALK_STEPS         4
#define STEP_HEIGHT_CM     5.0f
#define STEP_OUTWARD_CM    0.0f
#define SERVO_DELAY_MS     15
#define PHASE_DELAY_MS     150

#define MAX_STEP_DELTA_CM  3.5f
#define WALK_POLL_DELAY_MS 200

typedef struct {
    float x;
    float y;
    float z;
} point;

typedef struct {
    float delta;
} move_vect;

typedef struct {
    float alpha;
    float beta;
    float gamma;
} angles;

static const char *TAG = "Kinematics";

static i2c_master_bus_handle_t g_i2c_bus_handle = NULL;

static const float LEG_ANGLES_DEG[6] = {
     60.0f,
      0.0f,
    -60.0f,
   -120.0f,
    180.0f,
    120.0f
};

static const point LEGS_ENDS[6] = {
    {  COS_60 * FULL_NORMAL_LENGTH,   COS_30 * FULL_NORMAL_LENGTH, -STAND_HEIGHT_CM},
    {  1.0f   * FULL_NORMAL_LENGTH,   0.0f,                        -STAND_HEIGHT_CM},
    {  COS_60 * FULL_NORMAL_LENGTH,  -COS_30 * FULL_NORMAL_LENGTH, -STAND_HEIGHT_CM},
    { -COS_60 * FULL_NORMAL_LENGTH,  -COS_30 * FULL_NORMAL_LENGTH, -STAND_HEIGHT_CM},
    { -1.0f   * FULL_NORMAL_LENGTH,   0.0f,                        -STAND_HEIGHT_CM},
    { -COS_60 * FULL_NORMAL_LENGTH,   COS_30 * FULL_NORMAL_LENGTH, -STAND_HEIGHT_CM}
};

static const uint8_t LEG_CHANNELS[6][3] = {
    { 16 + 5,  16 + 6,  16 + 7  },
    { 16 + 9,  16 + 10, 16 + 11 },
    { 16 + 13, 16 + 14, 16 + 15 },
    { 5,       6,       7       },
    { 9,       10,      11      },
    { 13,      14,      15      }
};

static const uint8_t LEG_SERVO_IDS[6][3] = {
    { 3,  14, 8  },
    { 0,  17, 1  },
    { 7,  9,  2  },
    { 10, 15, 13 },
    { 12, 4,  6  },
    { 5,  11, 16 }
};

static const float ANGLE_TO_PWN_TABLE[18][3] = {
    {2.65f, 1.575f, 0.5f},
    {2.65f, 1.575f, 0.5f},
    {2.65f, 1.575f, 0.5f},
    {2.55f, 1.59f,  0.63f},
    {2.5f,  1.55f,  0.6f},
    {2.62f, 1.56f,  0.5f},
    {2.6f,  1.55f,  0.5f},
    {2.6f,  1.575f, 0.5f},
    {2.6f,  1.55f,  0.5f},
    {2.5f,  1.55f,  0.6f},
    {2.6f,  1.55f,  0.5f},
    {2.5f,  1.45f,  0.4f},
    {2.6f,  1.51f,  0.42f},
    {2.6f,  1.53f,  0.47f},
    {2.6f,  1.52f,  0.45f},
    {2.5f,  1.55f,  0.6f},
    {2.6f,  1.52f,  0.45f},
    {2.6f,  1.52f,  0.45f}
};

static inline float clampf(float val, float min_val, float max_val) {
    if (val < min_val) return min_val;
    if (val > max_val) return max_val;
    return val;
}

uint16_t convert_to_pca_value(float pulse_ms) {
    return (uint16_t)((pulse_ms / 20.0f) * 4096.0f);
}

float convert_angle_to_pulse_ms(float angle, int servo_number) {
    angle = clampf(angle, -90.0f, 90.0f);
    float shifted_angle = angle + (MAX_RANGE / 2.0f);
    float max_ms = ANGLE_TO_PWN_TABLE[servo_number][MIN_ANGLE_INDEX];
    float min_ms = ANGLE_TO_PWN_TABLE[servo_number][MAX_ANGLE_INDEX];
    return min_ms + (shifted_angle / MAX_RANGE) * (max_ms - min_ms);
}

void set_servo_angle(pca9685_handle_t handles[2], uint8_t global_ch, uint8_t servo_id, float angle) {
    if (global_ch >= 32 || servo_id >= 18) {
        ESP_LOGE(TAG, "Некорректные параметры: ch=%d, servo_id=%d", global_ch, servo_id);
        return;
    }

    uint8_t pca_idx  = (global_ch > 15) ? 1 : 0;
    uint8_t local_ch = (global_ch > 15) ? (global_ch - 16) : global_ch;
    if (handles == NULL || handles[pca_idx] == NULL) {
        return;
    }

    uint16_t pwm_val = convert_to_pca_value(convert_angle_to_pulse_ms(angle, servo_id));
    pca9685_set_pwm(handles[pca_idx], local_ch, pwm_val);
    vTaskDelay(pdMS_TO_TICKS(SERVO_DELAY_MS));
}

void initialize_all_servos(pca9685_handle_t handles[2]) {
    for (int leg = 0; leg < 6; leg++) {
        if (leg == BROKEN_LEG) continue;
        for (int joint = 0; joint < 3; joint++) {
            set_servo_angle(handles, LEG_CHANNELS[leg][joint], LEG_SERVO_IDS[leg][joint], 0.0f);
        }
    }
}

point global_to_local(point global_pt, int leg_index) {
    float phi_rad = LEG_ANGLES_DEG[leg_index] * ((float)M_PI / 180.0f);
    float c = cosf(phi_rad);
    float s = sinf(phi_rad);

    point local_pt;
    local_pt.x =  global_pt.x * c + global_pt.y * s - CORP_HEXAGONE_SIDE_LENGTH;
    local_pt.y = -global_pt.x * s + global_pt.y * c;
    local_pt.z =  global_pt.z;
    return local_pt;
}

void calculate_angles(float length_mid, float length_feet, point *point_t_m, angles *angles_to_move) {
    if (angles_to_move == NULL || point_t_m == NULL) return;

    float gamma_buf = atan2f(point_t_m->y, point_t_m->x);
    float x_popr = sqrtf((point_t_m->x * point_t_m->x) + (point_t_m->y * point_t_m->y)) - LENGTH_COXA;

    float l_squared = (x_popr * x_popr) + (point_t_m->z * point_t_m->z);
    float l = sqrtf(l_squared);
    if (l < 1e-4f) return;

    float cos_alpha = ((length_mid * length_mid) + l_squared - (length_feet * length_feet)) / (2.0f * length_mid * l);
    float cos_beta  = ((length_feet * length_feet) + l_squared - (length_mid * length_mid)) / (2.0f * length_feet * l);

    cos_alpha = clampf(cos_alpha, -1.0f, 1.0f);
    cos_beta  = clampf(cos_beta,  -1.0f, 1.0f);

    float alpha_tri = acosf(cos_alpha);
    float beta_buf  = acosf(cos_beta) + alpha_tri;
    float alpha_buf = alpha_tri + atan2f(point_t_m->z, x_popr);

    angles_to_move->gamma = clampf(-((gamma_buf / (float)M_PI) * 180.0f), -90.0f, 90.0f);
    angles_to_move->alpha = clampf(-((alpha_buf / (float)M_PI) * 180.0f), -ALPHA_MAX_DEG, ALPHA_MAX_DEG);

    float beta_deg = (beta_buf / (float)M_PI) * 180.0f;
    beta_deg = -(beta_deg - 30.7f);
    angles_to_move->beta = clampf(beta_deg, -90.0f, 90.0f);
}

void move_leg_global(pca9685_handle_t handles[2], int leg_index, point global_pt) {
    if (leg_index == BROKEN_LEG) return;

    point local_pt = global_to_local(global_pt, leg_index);
    angles ang = {0};
    calculate_angles(LENGTH_MID, LENGTH_FEET, &local_pt, &ang);

    set_servo_angle(handles, LEG_CHANNELS[leg_index][ALPHA], LEG_SERVO_IDS[leg_index][ALPHA], ang.alpha);
    set_servo_angle(handles, LEG_CHANNELS[leg_index][BETA],  LEG_SERVO_IDS[leg_index][BETA],  ang.beta);
    set_servo_angle(handles, LEG_CHANNELS[leg_index][GAMMA], LEG_SERVO_IDS[leg_index][GAMMA], ang.gamma);
}

static point get_leg_home(int leg_index) {
    point p = LEGS_ENDS[leg_index];
    p.x += BODY_SHIFT_X;
    p.y += BODY_SHIFT_Y;
    return p;
}

static point shift_outward(point p, float extra_r) {
    float r = sqrtf(p.x * p.x + p.y * p.y);
    if (r > 1e-4f) {
        float scale = (r + extra_r) / r;
        p.x *= scale;
        p.y *= scale;
    }
    return p;
}

void stand_up(pca9685_handle_t handles[2], float height_cm) {
    ESP_LOGI(TAG, "Поднимаем корпус на %.1f см (5 ног)...", height_cm);

    for (int step = 1; step <= STAND_STEPS; step++) {
        float current_z = -height_cm * ((float)step / (float)STAND_STEPS);

        for (int leg = 0; leg < 6; leg++) {
            if (leg == BROKEN_LEG) continue;
            point p = get_leg_home(leg);
            p.z = current_z;
            move_leg_global(handles, leg, p);
        }
        vTaskDelay(pdMS_TO_TICKS(50));
    }
    ESP_LOGI(TAG, "Робот стоит на высоте %.1f см", height_cm);
}

void translate(pca9685_handle_t handles[2], move_vect *vector, bool reset_phase) {
    if (vector == NULL) return;
    float d  = vector->delta;
    float dx = DRIFT_COMP_X * (d / MAX_STEP_DELTA_CM);

    const int order[5] = {3, 4, 5, 1, 0};

    static float y_off[5] = {0.0f, 0.0f, 0.0f, 0.0f, 0.0f};
    static float x_off[5] = {0.0f, 0.0f, 0.0f, 0.0f, 0.0f};
    static float last_d = 0.0f;
    static bool initialized = false;

    if (!initialized || reset_phase || fabsf(d - last_d) > 0.6f) {
        for (int i = 0; i < 5; i++) {
            y_off[i] = -d  + (2.0f * d  * (float)i) / 4.0f;
            x_off[i] = -dx + (2.0f * dx * (float)i) / 4.0f;
            point p = get_leg_home(order[i]);
            p.x += x_off[i];
            p.y += y_off[i];
            move_leg_global(handles, order[i], p);
        }
        vTaskDelay(pdMS_TO_TICKS(PHASE_DELAY_MS));
        last_d = d;
        initialized = true;
    }

    for (int active = 0; active < 5; active++) {
        int swing_leg = order[active];
        float start_y = y_off[active];
        float start_x = x_off[active];

        point lift_p = shift_outward(get_leg_home(swing_leg), STEP_OUTWARD_CM);
        lift_p.x += start_x;
        lift_p.y += start_y;
        lift_p.z += STEP_HEIGHT_CM;
        move_leg_global(handles, swing_leg, lift_p);

        float push_step_y = (2.0f * d)  / 4.0f;
        float push_step_x = (2.0f * dx) / 4.0f;
        for (int s = 1; s <= WALK_STEPS; s++) {
            float t = (float)s / (float)WALK_STEPS;

            for (int i = 0; i < 5; i++) {
                int leg = order[i];
                if (i == active) {
                    point pa = shift_outward(get_leg_home(leg), STEP_OUTWARD_CM);
                    pa.x += start_x + (dx - start_x) * t;
                    pa.y += start_y + (d  - start_y) * t;
                    pa.z += STEP_HEIGHT_CM;
                    move_leg_global(handles, leg, pa);
                } else {
                    point pb = get_leg_home(leg);
                    pb.x += x_off[i] - push_step_x * t;
                    pb.y += y_off[i] - push_step_y * t;
                    move_leg_global(handles, leg, pb);
                }
            }
        }

        for (int i = 0; i < 5; i++) {
            if (i == active) {
                y_off[i] = d;
                x_off[i] = dx;
            } else {
                y_off[i] -= push_step_y;
                x_off[i] -= push_step_x;
            }
        }

        point down_p = get_leg_home(swing_leg);
        down_p.x += dx;
        down_p.y += d;
        move_leg_global(handles, swing_leg, down_p);
        vTaskDelay(pdMS_TO_TICKS(PHASE_DELAY_MS));
    }
}

static point rotate_point_cw(point p, float phi_deg) {
    float rad = phi_deg * ((float)M_PI / 180.0f);
    float c = cosf(rad);
    float s = sinf(rad);
    point res;
    res.x =  p.x * c + p.y * s;
    res.y = -p.x * s + p.y * c;
    res.z =  p.z;
    return res;
}

void rotate(pca9685_handle_t handles[2], float phi_deg, bool reset_phase) {
    const int order[5] = {3, 4, 5, 1, 0};
    static float ang_off[5] = {0.0f, 0.0f, 0.0f, 0.0f, 0.0f};
    static float last_phi = 0.0f;
    static bool rot_init = false;

    if (!rot_init || reset_phase || fabsf(phi_deg - last_phi) > 3.0f) {
        for (int i = 0; i < 5; i++) {
            ang_off[i] = -phi_deg + (2.0f * phi_deg * (float)i) / 4.0f;
            point p = rotate_point_cw(get_leg_home(order[i]), ang_off[i]);
            move_leg_global(handles, order[i], p);
        }
        vTaskDelay(pdMS_TO_TICKS(PHASE_DELAY_MS));
        last_phi = phi_deg;
        rot_init = true;
    }

    float push_ang = (2.0f * phi_deg) / 4.0f;
    for (int active = 0; active < 5; active++) {
        int swing_leg = order[active];
        float start_ang = ang_off[active];

        point lift_p = shift_outward(rotate_point_cw(get_leg_home(swing_leg), start_ang), STEP_OUTWARD_CM);
        lift_p.z += STEP_HEIGHT_CM;
        move_leg_global(handles, swing_leg, lift_p);

        for (int s = 1; s <= WALK_STEPS; s++) {
            float t = (float)s / (float)WALK_STEPS;

            for (int i = 0; i < 5; i++) {
                int leg = order[i];
                if (i == active) {
                    float cur_ang = start_ang + (phi_deg - start_ang) * t;
                    point pa = shift_outward(rotate_point_cw(get_leg_home(leg), cur_ang), STEP_OUTWARD_CM);
                    pa.z += STEP_HEIGHT_CM;
                    move_leg_global(handles, leg, pa);
                } else {
                    float cur_ang = ang_off[i] - push_ang * t;
                    point pb = rotate_point_cw(get_leg_home(leg), cur_ang);
                    move_leg_global(handles, leg, pb);
                }
            }
        }

        for (int i = 0; i < 5; i++) {
            if (i == active) {
                ang_off[i] = phi_deg;
            } else {
                ang_off[i] -= push_ang;
            }
        }

        point down_p = rotate_point_cw(get_leg_home(swing_leg), phi_deg);
        move_leg_global(handles, swing_leg, down_p);
        vTaskDelay(pdMS_TO_TICKS(PHASE_DELAY_MS));
    }
}

static void kinematics_run(void) {
    pca9685_handle_t pca_handles[2] = { NULL, NULL };

    pca9685_info_t info0 = PCA9685_DEFAULT_INFO();
    ESP_ERROR_CHECK(pca9685_create(g_i2c_bus_handle, info0, &pca_handles[0]));
    ESP_ERROR_CHECK(pca9685_config(pca_handles[0], PCA9685_DEFAULT_CONFIG()));

    pca9685_info_t info1 = PCA9685_DEFAULT_INFO();
    info1.address = 0x41;
    ESP_ERROR_CHECK(pca9685_create(g_i2c_bus_handle, info1, &pca_handles[1]));
    ESP_ERROR_CHECK(pca9685_config(pca_handles[1], PCA9685_DEFAULT_CONFIG()));

    initialize_all_servos(pca_handles);
    vTaskDelay(pdMS_TO_TICKS(1000));

    stand_up(pca_handles, STAND_HEIGHT_CM);
    vTaskDelay(pdMS_TO_TICKS(1000));

    move_vect step_fwd = { .delta = MAX_STEP_DELTA_CM };

    while (1) {
        translate(pca_handles, &step_fwd, false);
        vTaskDelay(pdMS_TO_TICKS(WALK_POLL_DELAY_MS));
    }
}

#ifdef __cplusplus
extern "C"
#endif
void app_main(void)
{
    i2c_master_bus_config_t bus_config = {
        .i2c_port = I2C_HOST,
        .sda_io_num = I2C_SDA_GPIO,
        .scl_io_num = I2C_SCL_GPIO,
        .clk_source = I2C_CLK_SRC_DEFAULT,
        .glitch_ignore_cnt = 7,
        .flags = { .enable_internal_pullup = true },
    };
    ESP_ERROR_CHECK(i2c_new_master_bus(&bus_config, &g_i2c_bus_handle));

    kinematics_run();
}
