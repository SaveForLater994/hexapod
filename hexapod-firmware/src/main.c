#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <math.h>
#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"
#include "freertos/task.h"
#include "driver/i2c_master.h"
#include "esp_log.h"
#include "esp_timer.h"
#include "pca9685.h"
#include "vl53l0x.h"
#include "save_indication.h"
#include "server.h"
#include "data.pb.h"
#include "pb_encode.h"
#include "../robotCommand.h"

#define I2C_SDA_GPIO GPIO_NUM_21
#define I2C_SCL_GPIO GPIO_NUM_22
#define I2C_HOST     I2C_NUM_0

// Адреса двух лазерных ИК-датчиков расстояния VL53L0X (посадочные места справа на плате, общая шина I2C_NUM_0)
#define VL53L0X_1_I2C_ADDR         0x30
#define VL53L0X_2_I2C_ADDR         0x31
#define VL53L0X_1_XSHUT_GPIO       GPIO_NUM_16
#define VL53L0X_2_XSHUT_GPIO       GPIO_NUM_14
#define VL53L0X_POLL_MS            500  // Период опроса обоих дальномеров (мс)
#define VL53L0X_RETRY_DELAY_MS     5000 // Пауза перед повторной попыткой инициализации при отсутствии датчиков (5 с)
#define VL53L0X_OFFSET_CALIB_MM    80   // Встроенная калибровка смещения датчиков (+8 см)
#define VL53L0X_OBSTACLE_MM        150  // Порог остановки перед препятствием (15 см)
#define VL53L0X_DIFF_THRESHOLD_MM  150  // Максимально допустимое расхождение дублирующих датчиков (15 см)

#define MAX_RANGE 180.0f
#define MIN_ANGLE_INDEX     0
#define NEUTRAL_ANGLE_INDEX 1
#define MAX_ANGLE_INDEX     2

// Геометрия робота (в сантиметрах)
#define LENGTH_COXA               4.0f
#define LENGTH_MID                10.5f
#define LENGTH_FEET               20.5f
#define CORP_HEXAGONE_SIDE_LENGTH 13.0f // 130 мм от центра корпуса до оси coxa
#define NORMAL_LEG_LENGTH         11.0f // Ноги ближе под корпус для разгрузки креплений coxa
#define FULL_NORMAL_LENGTH        (CORP_HEXAGONE_SIDE_LENGTH + NORMAL_LEG_LENGTH + LENGTH_COXA)

#define COS_60 0.5f
#define COS_30 0.8660254f

#define GAMMA 0
#define ALPHA 1
#define BETA  2

// Режим работы на 5 ногах
#define BROKEN_LEG         2     // Отключённая нога (правая задняя)
#define BODY_SHIFT_X       0.0f  // Убрано лишнее смещение корпуса
#define BODY_SHIFT_Y       0.0f
#define DRIFT_COMP_X      -1.0f  // Компенсация увода вправо (если начнёт уводить влево — уменьшите по модулю)

// Параметры стойки, ограничений и походки
#define STAND_HEIGHT_CM    18.0f // Высота подъёма корпуса (ноги стоят почти вертикально под собой)
#define ALPHA_MAX_DEG      45.0f // Механическое ограничение среднего звена (±45°)
#define STAND_STEPS        10    // Количество промежуточных шагов для плавного подъёма
#define WALK_STEPS         4     // Количество промежуточных точек на полушаг (против проскальзывания)
#define STEP_HEIGHT_CM     5.0f  // Высота подъёма ноги при шаге (см)
#define STEP_OUTWARD_CM    0.0f  // Убран выброс кончика ноги наружу при подъёме
#define SERVO_DELAY_MS     15    // Пауза между отправками на сервы (защита от просадки)
#define PHASE_DELAY_MS     150   // Пауза между фазами шага

// Параметры управления из очереди джойстика
#define JOY_DEADZONE          10.0f // Мёртвая зона стика (диапазон -100..100)
#define YAW_DEADZONE          0.1f  // Мёртвая зона поворота (нормализовано -1..1)
#define MAX_STEP_DELTA_CM     3.5f  // Максимальный полушаг (размах 7 см)
#define MAX_ROTATE_DEG        15.0f // Максимальный угол поворота за цикл
#define INDICATION_POLL_MS    200   // Период опроса платы индикации
#define TELEMETRY_PERIOD_MS   200   // Период отправки телеметрии на сервер
#define WALK_POLL_DELAY_MS    200   // Пауза цикла ходьбы (как в прошлом main)
#define PCA_RETRY_INTERVAL_MS 10000 // Период проверки подключения плат PCA9685 (10 с)

typedef struct {
    float x;
    float y;
    float z;
} point;

typedef struct {
    float delta; // + вперед (по +Y), - назад (по -Y)
} move_vect;

typedef struct {
    float alpha;
    float beta;
    float gamma;
} angles;

typedef struct {
    QueueHandle_t joystick_queue;
    QueueHandle_t leg_angles_queue;
    QueueHandle_t telemetry_queue;
    QueueHandle_t command_queue;
    QueueHandle_t error_queue;
} app_queues_t;

static const char *TAG = "HexapodMain";

static app_queues_t g_queues = {0};
static i2c_master_bus_handle_t g_i2c_bus_handle = NULL;
static volatile bool g_is_powered = true;
static volatile uint32_t g_walk_mode = 2; // 1 = tripod, 2 = wave, 3 = ripple
static volatile bool g_obstacle_detected = false;
static volatile uint16_t g_vl53_dist_mm[2] = { VL53L0X_OUT_OF_RANGE_MM, VL53L0X_OUT_OF_RANGE_MM };
static angles g_leg_angles[6] = {0};
static bool g_leg_working[6] = { true, true, false, true, true, true };

// Углы установки ног 0..5 (обход по часовой стрелке от правой передней)
static const float LEG_ANGLES_DEG[6] = {
     60.0f,  // Нога 0 (правая передняя)
      0.0f,  // Нога 1 (правая средняя)
    -60.0f,  // Нога 2 (правая задняя — отключена)
   -120.0f,  // Нога 3 (левая задняя)
    180.0f,  // Нога 4 (левая средняя)
    120.0f   // Нога 5 (левая передняя)
};

// Координаты концов ног относительно центра корпуса в рабочем положении стоя (строго по осям установки ног)
static const point LEGS_ENDS[6] = {
    {  COS_60 * FULL_NORMAL_LENGTH,   COS_30 * FULL_NORMAL_LENGTH, -STAND_HEIGHT_CM}, // Нога 0 (+60°)
    {  1.0f   * FULL_NORMAL_LENGTH,   0.0f,                        -STAND_HEIGHT_CM}, // Нога 1 (0°)
    {  COS_60 * FULL_NORMAL_LENGTH,  -COS_30 * FULL_NORMAL_LENGTH, -STAND_HEIGHT_CM}, // Нога 2 (отключена)
    { -COS_60 * FULL_NORMAL_LENGTH,  -COS_30 * FULL_NORMAL_LENGTH, -STAND_HEIGHT_CM}, // Нога 3 (-120°)
    { -1.0f   * FULL_NORMAL_LENGTH,   0.0f,                        -STAND_HEIGHT_CM}, // Нога 4 (180°)
    { -COS_60 * FULL_NORMAL_LENGTH,   COS_30 * FULL_NORMAL_LENGTH, -STAND_HEIGHT_CM}  // Нога 5 (+120°)
};

// Сквозные каналы PCA9685: 0..15 -> плата 0x40, 16..31 -> плата 0x41
// Порядок в строке: [0] = gamma, [1] = alpha, [2] = beta
static const uint8_t LEG_CHANNELS[6][3] = {
    { 16 + 5,  16 + 6,  16 + 7  }, // Нога 0 (0x41: ch 5, 6, 7)
    { 16 + 9,  16 + 10, 16 + 11 }, // Нога 1 (0x41: ch 9, 10, 11)
    { 16 + 13, 16 + 14, 16 + 15 }, // Нога 2 (0x41: ch 13, 14, 15)
    { 5,       6,       7       }, // Нога 3 (0x40: ch 5, 6, 7)
    { 9,       10,      11      }, // Нога 4 (0x40: ch 9, 10, 11)
    { 13,      14,      15      }  // Нога 5 (0x40: ch 13, 14, 15)
};

// Индексы сервоприводов в ANGLE_TO_PWN_TABLE (0..17)
static const uint8_t LEG_SERVO_IDS[6][3] = {
    { 3,  14, 8  }, // Нога 0
    { 0,  17, 1  }, // Нога 1
    { 7,  9,  2  }, // Нога 2
    { 10, 15, 13 }, // Нога 3
    { 12, 4,  6  }, // Нога 4
    { 5,  11, 16 }  // Нога 5
};

// +90, 0, -90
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

static const char *LEG_DISCONNECTED_ALERTS[6] = {
    "Leg 1 (GPIO25): servo jumper disconnected",
    "Leg 2 (GPIO26): servo jumper disconnected",
    "Leg 3 (GPIO27): servo jumper disconnected",
    "Leg 4 (GPIO33): servo jumper disconnected",
    "Leg 5 (GPIO32): servo jumper disconnected",
    "Leg 6 (GPIO17): servo jumper disconnected"
};

static bool encode_alert_string_cb(pb_ostream_t *stream, const pb_field_t *field, void * const *arg) {
    const char *str = (const char *)(*arg);
    if (str == NULL) {
        return true;
    }
    if (!pb_encode_tag_for_field(stream, field)) {
        return false;
    }
    return pb_encode_string(stream, (const uint8_t *)str, strlen(str));
}

static void push_server_alert(uint32_t code, const char *static_message) {
    if (g_queues.error_queue == NULL) {
        return;
    }
    robot_data_Alert alert = robot_data_Alert_init_zero;
    alert.code = code;
    alert.message.funcs.encode = encode_alert_string_cb;
    alert.message.arg = (void *)static_message;

    if (xQueueSend(g_queues.error_queue, &alert, 0) == pdTRUE) {
        server_trigger_alert_send();
    }
}

static robot_data_LegData make_leg_telemetry(int leg_idx) {
    robot_data_LegData data = robot_data_LegData_init_zero;
    data.coxa_angle  = g_leg_angles[leg_idx].gamma;
    data.femur_angle = g_leg_angles[leg_idx].alpha;
    data.tibia_angle = g_leg_angles[leg_idx].beta;
    data.is_working  = g_leg_working[leg_idx];
    return data;
}

static void push_server_telemetry(void) {
    if (g_queues.telemetry_queue == NULL) {
        return;
    }

    // Если хотя бы один VL53L0X даёт валидное измерение — отправляем дистанцию в см, иначе -1 (прочерк на фронте)
    uint16_t d1 = g_vl53_dist_mm[0];
    uint16_t d2 = g_vl53_dist_mm[1];
    bool v1 = (d1 > 0) && (d1 < VL53L0X_OUT_OF_RANGE_MM);
    bool v2 = (d2 > 0) && (d2 < VL53L0X_OUT_OF_RANGE_MM);
    float measured_cm = -1.0f;
    if (v1 && v2) {
        measured_cm = ((float)(d1 + d2) * 0.5f) / 10.0f;
    } else if (v1) {
        measured_cm = (float)d1 / 10.0f;
    } else if (v2) {
        measured_cm = (float)d2 / 10.0f;
    }

    robot_data_Telemetry pkt = robot_data_Telemetry_init_zero;
    pkt.pitch              = 0.0f;
    pkt.roll               = 0.0f;
    pkt.floor_height       = measured_cm;
    pkt.is_powered         = g_is_powered;
    pkt.battery_percentage = -1.0f; // < 0: питание от БП (подключение не от батареи)
    pkt.current_walk_mode  = g_walk_mode;

    // Соответствие индексов ног: 0=RF, 1=RM, 2=RB, 3=LB, 4=LM, 5=LF
    pkt.has_right_front  = true;
    pkt.right_front      = make_leg_telemetry(0);
    pkt.has_right_middle = true;
    pkt.right_middle     = make_leg_telemetry(1);
    pkt.has_right_back   = true;
    pkt.right_back       = make_leg_telemetry(2);
    pkt.has_left_back    = true;
    pkt.left_back        = make_leg_telemetry(3);
    pkt.has_left_middle  = true;
    pkt.left_middle      = make_leg_telemetry(4);
    pkt.has_left_front   = true;
    pkt.left_front       = make_leg_telemetry(5);

    xQueueOverwrite(g_queues.telemetry_queue, &pkt);
    server_trigger_telemetry_send();
}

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
    float max_ms = ANGLE_TO_PWN_TABLE[servo_number][MIN_ANGLE_INDEX]; // +90
    float min_ms = ANGLE_TO_PWN_TABLE[servo_number][MAX_ANGLE_INDEX]; // -90
    return min_ms + (shifted_angle / MAX_RANGE) * (max_ms - min_ms);
}

// Отправка угла на конкретный канал с калибровкой конкретного сервопривода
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

// Выставление всех рабочих сервоприводов в ноль (нейтраль), пропуская сломанную ногу
void initialize_all_servos(pca9685_handle_t handles[2]) {
    for (int leg = 0; leg < 6; leg++) {
        if (leg == BROKEN_LEG) continue;
        g_leg_angles[leg].gamma = 0.0f;
        g_leg_angles[leg].alpha = 0.0f;
        g_leg_angles[leg].beta  = 0.0f;
        for (int joint = 0; joint < 3; joint++) {
            set_servo_angle(handles, LEG_CHANNELS[leg][joint], LEG_SERVO_IDS[leg][joint], 0.0f);
        }
    }
}

// Перевод глобальных координат (от центра корпуса) в локальные координаты ноги (от оси coxa)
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

    // Инвертированный знак gamma для корректного направления вперёд
    angles_to_move->gamma = clampf(-((gamma_buf / (float)M_PI) * 180.0f), -90.0f, 90.0f);
    angles_to_move->alpha = clampf(-((alpha_buf / (float)M_PI) * 180.0f), -ALPHA_MAX_DEG, ALPHA_MAX_DEG);

    float beta_deg = (beta_buf / (float)M_PI) * 180.0f;
    beta_deg = -(beta_deg - 30.7f);
    angles_to_move->beta = clampf(beta_deg, -90.0f, 90.0f);
}

// Установка одной ноги в глобальную точку (сначала подъём/опускание, затем поворот)
void move_leg_global(pca9685_handle_t handles[2], int leg_index, point global_pt) {
    if (leg_index == BROKEN_LEG) return;

    point local_pt = global_to_local(global_pt, leg_index);
    angles ang = {0};
    calculate_angles(LENGTH_MID, LENGTH_FEET, &local_pt, &ang);

    g_leg_angles[leg_index] = ang;

    set_servo_angle(handles, LEG_CHANNELS[leg_index][ALPHA], LEG_SERVO_IDS[leg_index][ALPHA], ang.alpha);
    set_servo_angle(handles, LEG_CHANNELS[leg_index][BETA],  LEG_SERVO_IDS[leg_index][BETA],  ang.beta);
    set_servo_angle(handles, LEG_CHANNELS[leg_index][GAMMA], LEG_SERVO_IDS[leg_index][GAMMA], ang.gamma);
}

// Возвращает нейтральную точку ноги с учётом смещения центра масс от сломанной ноги
static point get_leg_home(int leg_index) {
    point p = LEGS_ENDS[leg_index];
    p.x += BODY_SHIFT_X;
    p.y += BODY_SHIFT_Y;
    return p;
}

// Смещает точку ноги наружу от центра корпуса на extra_r (см)
static point shift_outward(point p, float extra_r) {
    float r = sqrtf(p.x * p.x + p.y * p.y);
    if (r > 1e-4f) {
        float scale = (r + extra_r) / r;
        p.x *= scale;
        p.y *= scale;
    }
    return p;
}

// Плавный подъём корпуса на высоту height_cm после нейтрального положения (5 ног)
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

// Волновая походка на 5 ногах (+ вперед, - назад) с компенсацией бокового увода
void translate(pca9685_handle_t handles[2], move_vect *vector, bool reset_phase) {
    if (vector == NULL) return;
    float d  = vector->delta;
    float dx = DRIFT_COMP_X * (d / MAX_STEP_DELTA_CM);

    // Порядок переноса рабочих ног (от задних к передним)
    const int order[5] = {3, 4, 5, 1, 0};

    // Текущее смещение по Y и X для каждой ноги в порядке order[]
    static float y_off[5] = {0.0f, 0.0f, 0.0f, 0.0f, 0.0f};
    static float x_off[5] = {0.0f, 0.0f, 0.0f, 0.0f, 0.0f};
    static float last_d = 0.0f;
    static bool initialized = false;

    // При первом вызове, смене направления/режима или существенном изменении шага заново распределяем фазы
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

    // Полный цикл: по очереди переносим каждую из 5 ног
    for (int active = 0; active < 5; active++) {
        int swing_leg = order[active];
        float start_y = y_off[active];
        float start_x = x_off[active];

        // 1. Отрываем переносимую ногу от пола
        point lift_p = shift_outward(get_leg_home(swing_leg), STEP_OUTWARD_CM);
        lift_p.x += start_x;
        lift_p.y += start_y;
        lift_p.z += STEP_HEIGHT_CM;
        move_leg_global(handles, swing_leg, lift_p);

        // 2. Плавно переносим active в (+dx, +d), а остальные 4 толкают корпус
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

        // Обновляем запомненные позиции
        for (int i = 0; i < 5; i++) {
            if (i == active) {
                y_off[i] = d;
                x_off[i] = dx;
            } else {
                y_off[i] -= push_step_y;
                x_off[i] -= push_step_x;
            }
        }

        // 3. Опускаем переносимую ногу на пол в точке (+dx, +d)
        point down_p = get_leg_home(swing_leg);
        down_p.x += dx;
        down_p.y += d;
        move_leg_global(handles, swing_leg, down_p);
        vTaskDelay(pdMS_TO_TICKS(PHASE_DELAY_MS));
    }
}

// Вспомогательная функция: поворот точки (x, y) по часовой стрелке на угол phi_deg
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

// Волновой поворот корпуса на месте на 5 ногах (+ по часовой, - против часовой)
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

        // 1. Отрываем переносимую ногу от пола
        point lift_p = shift_outward(rotate_point_cw(get_leg_home(swing_leg), start_ang), STEP_OUTWARD_CM);
        lift_p.z += STEP_HEIGHT_CM;
        move_leg_global(handles, swing_leg, lift_p);

        // 2. Переносим active на +phi_deg, остальные 4 поворачивают корпус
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

        // 3. Опускаем переносимую ногу
        point down_p = rotate_point_cw(get_leg_home(swing_leg), phi_deg);
        move_leg_global(handles, swing_leg, down_p);
        vTaskDelay(pdMS_TO_TICKS(PHASE_DELAY_MS));
    }
}

// Калибровка конкретного канала (0..15 -> плата 0x40, 16..31 -> плата 0x41)
void calibrate_channel_ms(pca9685_handle_t handles[2], uint8_t global_ch, float pulse_ms) {
    if (global_ch >= 32) {
        ESP_LOGE(TAG, "Некорректный канал: %d (допустимо 0..31)", global_ch);
        return;
    }

    uint8_t pca_idx  = (global_ch > 15) ? 1 : 0;
    uint8_t local_ch = (global_ch > 15) ? (global_ch - 16) : global_ch;
    uint16_t pwm_val = convert_to_pca_value(pulse_ms);

    esp_err_t err = pca9685_set_pwm(handles[pca_idx], local_ch, pwm_val);
    if (err != ESP_OK) {
        ESP_LOGE(TAG, "Ошибка калибровки (PCA %d, ch %d): %s", pca_idx, local_ch, esp_err_to_name(err));
    } else {
        ESP_LOGI(TAG, "Калибровка: плата 0x%02X, канал %d -> %.3f мс (PWM=%u)",
                 (pca_idx == 0 ? 0x40 : 0x41), local_ch, pulse_ms, pwm_val);
    }
}

// Выставляет конкретный сустав ноги на заданный угол (-90.0f, 0.0f, +90.0f)
void calibrate_leg_joint(pca9685_handle_t handles[2], int leg, int joint, float angle) {
    uint8_t ch = LEG_CHANNELS[leg][joint];
    uint8_t id = LEG_SERVO_IDS[leg][joint];
    float pulse_ms = convert_angle_to_pulse_ms(angle, id);

    ESP_LOGI(TAG, "Нога %d, сустав %d -> угол %.1f°", leg, joint, angle);
    calibrate_channel_ms(handles, ch, pulse_ms);
}

// Задача опроса платы световой индикации (save_indication) и отправки событий/телеметрии на сервер
static void indication_telemetry_task(void *arg) {
    while (save_indication_init() != ESP_OK) {
        ESP_LOGI(TAG, "save_indication: ожидание инициализации, повтор через 5 с");
        vTaskDelay(pdMS_TO_TICKS(VL53L0X_RETRY_DELAY_MS));
    }

    const uint32_t telemetry_every_n = (TELEMETRY_PERIOD_MS >= INDICATION_POLL_MS)
                                           ? (TELEMETRY_PERIOD_MS / INDICATION_POLL_MS)
                                           : 1;
    uint32_t tick_cnt = 0;

    while (1) {
        bool working[SAVE_IND_LED_COUNT] = {0};
        uint8_t changed_mask = 0;

        if (save_indication_poll(working, &changed_mask)) {
            for (int i = 0; i < SAVE_IND_LED_COUNT; i++) {
                g_leg_working[i] = working[i];
                if ((changed_mask & (1U << i)) && !working[i]) {
                    push_server_alert(201U + (uint32_t)i, LEG_DISCONNECTED_ALERTS[i]);
                }
            }
            push_server_telemetry();
        }

        tick_cnt++;
        if (tick_cnt >= telemetry_every_n) {
            tick_cnt = 0;
            push_server_telemetry();
        }

        vTaskDelay(pdMS_TO_TICKS(INDICATION_POLL_MS));
    }
}

// Задача опроса двух ИК-датчиков расстояния VL53L0X (0x30 и 0x31) на общей шине I2C
static void distance_sensors_task(void *arg) {
    vl53l0x_handle_t sensor1 = NULL;
    vl53l0x_handle_t sensor2 = NULL;

    bool prev_obstacle = false;
    bool prev_mismatch = false;

    while (1) {
        // Если датчики не подключены — не выводим esp_err, пробуем снова через 5 секунд
        if (sensor1 == NULL && sensor2 == NULL) {
            esp_err_t init_err = vl53l0x_init_pair(g_i2c_bus_handle,
                                                   VL53L0X_1_XSHUT_GPIO, VL53L0X_1_I2C_ADDR, &sensor1,
                                                   VL53L0X_2_XSHUT_GPIO, VL53L0X_2_I2C_ADDR, &sensor2);
            if (init_err != ESP_OK || (sensor1 == NULL && sensor2 == NULL)) {
                g_obstacle_detected = false;
                ESP_LOGI(TAG, "VL53L0X: датчики не подключены, повторная попытка через 5 с");
                vTaskDelay(pdMS_TO_TICKS(VL53L0X_RETRY_DELAY_MS));
                continue;
            }
            if (sensor1 != NULL) vl53l0x_set_offset_mm(sensor1, VL53L0X_OFFSET_CALIB_MM);
            if (sensor2 != NULL) vl53l0x_set_offset_mm(sensor2, VL53L0X_OFFSET_CALIB_MM);
            ESP_LOGI(TAG, "VL53L0X: подключены (S1=%s, S2=%s, калибровка +%d мм)",
                     sensor1 ? "OK" : "OFF", sensor2 ? "OK" : "OFF", VL53L0X_OFFSET_CALIB_MM);
        }

        uint16_t d1 = VL53L0X_OUT_OF_RANGE_MM;
        uint16_t d2 = VL53L0X_OUT_OF_RANGE_MM;
        bool ok1 = (sensor1 != NULL) && (vl53l0x_read_range_mm(sensor1, &d1) == ESP_OK);
        bool ok2 = (sensor2 != NULL) && (vl53l0x_read_range_mm(sensor2, &d2) == ESP_OK);

        // Если оба датчика перестали отвечать — сбрасываем и пробуем переинициализацию через 5 с
        if (!ok1 && !ok2) {
            if (sensor1 != NULL) { vl53l0x_delete(sensor1); sensor1 = NULL; }
            if (sensor2 != NULL) { vl53l0x_delete(sensor2); sensor2 = NULL; }
            g_vl53_dist_mm[0] = VL53L0X_OUT_OF_RANGE_MM;
            g_vl53_dist_mm[1] = VL53L0X_OUT_OF_RANGE_MM;
            g_obstacle_detected = false;
            ESP_LOGI(TAG, "VL53L0X: нет ответа от датчиков, перезапуск через 5 с");
            vTaskDelay(pdMS_TO_TICKS(VL53L0X_RETRY_DELAY_MS));
            continue;
        }

        if (ok1) g_vl53_dist_mm[0] = d1;
        if (ok2) g_vl53_dist_mm[1] = d2;

        ESP_LOGI(TAG, "VL53L0X: S1=%u мм (%s), S2=%u мм (%s)",
                 (unsigned)d1, ok1 ? "OK" : "N/A",
                 (unsigned)d2, ok2 ? "OK" : "N/A");

        bool valid1 = ok1 && (d1 > 0) && (d1 < VL53L0X_OUT_OF_RANGE_MM);
        bool valid2 = ok2 && (d2 > 0) && (d2 < VL53L0X_OUT_OF_RANGE_MM);

        // Контроль расхождения показаний двух дублирующих датчиков
        bool mismatch = false;
        if (valid1 && valid2) {
            int diff = (int)d1 - (int)d2;
            if (diff < 0) diff = -diff;
            mismatch = (diff > VL53L0X_DIFF_THRESHOLD_MM);
        }
        if (mismatch && !prev_mismatch) {
            ESP_LOGI(TAG, "VL53L0X: расхождение показаний S1=%u мм, S2=%u мм", d1, d2);
            push_server_alert(302, "VL53L0X: dual sensor reading mismatch");
        }
        prev_mismatch = mismatch;

        // Обнаружение препятствия впереди
        uint16_t min_dist = VL53L0X_OUT_OF_RANGE_MM;
        if (valid1 && d1 < min_dist) min_dist = d1;
        if (valid2 && d2 < min_dist) min_dist = d2;

        bool obstacle = (min_dist < VL53L0X_OBSTACLE_MM);
        g_obstacle_detected = obstacle;

        if (obstacle && !prev_obstacle) {
            ESP_LOGI(TAG, "VL53L0X: препятствие впереди (S1=%u мм, S2=%u мм)", d1, d2);
            push_server_alert(303, "VL53L0X: obstacle detected ahead");
        }
        prev_obstacle = obstacle;

        vTaskDelay(pdMS_TO_TICKS(VL53L0X_POLL_MS));
    }
}

static bool try_init_pca9685(pca9685_handle_t pca_handles[2]) {
    if (pca_handles[0] == NULL) {
        pca9685_info_t info0 = PCA9685_DEFAULT_INFO(); // 0x40
        if (pca9685_create(g_i2c_bus_handle, info0, &pca_handles[0]) == ESP_OK) {
            if (pca9685_config(pca_handles[0], PCA9685_DEFAULT_CONFIG()) != ESP_OK) {
                pca9685_delete(pca_handles[0]);
                pca_handles[0] = NULL;
            }
        }
    }

    if (pca_handles[1] == NULL) {
        pca9685_info_t info1 = PCA9685_DEFAULT_INFO();
        info1.address = 0x41;                          // 0x41
        if (pca9685_create(g_i2c_bus_handle, info1, &pca_handles[1]) == ESP_OK) {
            if (pca9685_config(pca_handles[1], PCA9685_DEFAULT_CONFIG()) != ESP_OK) {
                pca9685_delete(pca_handles[1]);
                pca_handles[1] = NULL;
            }
        }
    }

    return (pca_handles[0] != NULL || pca_handles[1] != NULL);
}

// Задача ходьбы: проверяет подключение PCA9685 раз в 10 с; при наличии поднимает робота и выполняет шаги по очереди джойстика
static void walk_task(void *arg) {
    pca9685_handle_t pca_handles[2] = { NULL, NULL };
    bool pca_ready = false;
    int64_t last_pca_check_us = -((int64_t)PCA_RETRY_INTERVAL_MS * 1000); // проверить сразу на первой итерации

    ESP_LOGI(TAG, "walk_task: основной цикл запущен");

    robot_command cmd = {0};
    robot_data_Joystick joy = robot_data_Joystick_init_zero;
    int gait_state = 0; // 0=idle, 1=fwd, 2=bwd, 3=rot_cw, 4=rot_ccw

    while (1) {
        // Проверка подключения плат PCA9685 раз в 10 секунд, пока они не найдены
        if (!pca_ready) {
            int64_t now_us = esp_timer_get_time();
            if ((now_us - last_pca_check_us) >= ((int64_t)PCA_RETRY_INTERVAL_MS * 1000)) {
                last_pca_check_us = now_us;
                if (try_init_pca9685(pca_handles)) {
                    pca_ready = true;
                    ESP_LOGI(TAG, "PCA9685: подключены (0x40=%s, 0x41=%s) — встаём в стойку",
                             pca_handles[0] ? "OK" : "OFF", pca_handles[1] ? "OK" : "OFF");
                    initialize_all_servos(pca_handles);
                    vTaskDelay(pdMS_TO_TICKS(1000));
                    stand_up(pca_handles, STAND_HEIGHT_CM);
                    vTaskDelay(pdMS_TO_TICKS(1000));
                } else {
                    ESP_LOGI(TAG, "PCA9685: платы не найдены, повторная проверка через 10 с");
                }
            }
        }

        // Обработка команд из очереди сервера (/api/power, /api/mode, /api/stop)
        while (xQueueReceive(g_queues.command_queue, &cmd, 0) == pdTRUE) {
            if (cmd.type == POWER_ON) {
                bool next_power = (cmd.param != 0);
                if (next_power && !g_is_powered) {
                    ESP_LOGI(TAG, "Команда POWER ON: подъём корпуса");
                    if (pca_ready) {
                        initialize_all_servos(pca_handles);
                        vTaskDelay(pdMS_TO_TICKS(300));
                        stand_up(pca_handles, STAND_HEIGHT_CM);
                    }
                } else if (!next_power && g_is_powered) {
                    ESP_LOGI(TAG, "Команда POWER OFF: перевод серв в нейтраль");
                    if (pca_ready) {
                        initialize_all_servos(pca_handles);
                    }
                }
                g_is_powered = next_power;
                push_server_telemetry();
            } else if (cmd.type == CHANGE_WALK_TYPE) {
                g_walk_mode = (uint32_t)cmd.param;
                ESP_LOGI(TAG, "Команда CHANGE_WALK_TYPE: mode=%u", (unsigned)g_walk_mode);
                push_server_telemetry();
            }
        }

        if (!g_is_powered) {
            vTaskDelay(pdMS_TO_TICKS(WALK_POLL_DELAY_MS));
            continue;
        }

        // Чтение актуальных данных джойстика из очереди сервера
        if (xQueuePeek(g_queues.joystick_queue, &joy, 0) == pdTRUE) {
            float joy_x = joy.has_position ? joy.position.X : 0.0f;
            float joy_y = joy.has_position ? joy.position.Y : 0.0f;
            float yaw_norm = (fabsf(joy.yaw) > 1.0f) ? (joy.yaw / 100.0f) : joy.yaw;
            yaw_norm = clampf(yaw_norm, -1.0f, 1.0f);

            if (fabsf(joy_y) > JOY_DEADZONE) {
                if (joy_y > 0.0f && g_obstacle_detected) {
                    ESP_LOGI(TAG, "WALK [BLOCKED]: препятствие впереди (S1=%u мм, S2=%u мм)",
                             (unsigned)g_vl53_dist_mm[0], (unsigned)g_vl53_dist_mm[1]);
                    gait_state = 0;
                } else {
                    float norm_y = clampf((fabsf(joy_y) - JOY_DEADZONE) / (100.0f - JOY_DEADZONE), 0.0f, 1.0f);
                    float step_mag = 2.0f + norm_y * (MAX_STEP_DELTA_CM - 2.0f);
                    float delta = (joy_y > 0.0f) ? step_mag : -step_mag;
                    int next_state = (delta > 0.0f) ? 1 : 2;
                    bool reset_phase = (gait_state != next_state);

                    ESP_LOGI(TAG, "WALK: translate delta=%.2f см (joy_y=%.1f, mode=%u)",
                             delta, joy_y, (unsigned)g_walk_mode);
                    if (pca_ready) {
                        move_vect step = { .delta = delta };
                        translate(pca_handles, &step, reset_phase);
                    }
                    gait_state = next_state;
                }
            } else if (fabsf(yaw_norm) > YAW_DEADZONE) {
                float phi = yaw_norm * MAX_ROTATE_DEG;
                int next_state = (phi > 0.0f) ? 3 : 4;
                bool reset_phase = (gait_state != next_state);

                ESP_LOGI(TAG, "WALK: rotate phi=%.2f° (yaw=%.2f)", phi, yaw_norm);
                if (pca_ready) {
                    rotate(pca_handles, phi, reset_phase);
                }
                gait_state = next_state;
            } else if (fabsf(joy_x) > JOY_DEADZONE) {
                float phi = clampf(joy_x / 100.0f, -1.0f, 1.0f) * MAX_ROTATE_DEG;
                int next_state = (phi > 0.0f) ? 3 : 4;
                bool reset_phase = (gait_state != next_state);

                ESP_LOGI(TAG, "WALK: rotate phi=%.2f° (joy_x=%.1f)", phi, joy_x);
                if (pca_ready) {
                    rotate(pca_handles, phi, reset_phase);
                }
                gait_state = next_state;
            } else {
                gait_state = 0;
            }
        }

        vTaskDelay(pdMS_TO_TICKS(WALK_POLL_DELAY_MS));
    }
}

#ifdef __cplusplus
extern "C"
#endif
void app_main(void)
{
    g_queues.joystick_queue   = xQueueCreate(1, sizeof(robot_data_Joystick));   // очередь команд с джойстика
    g_queues.leg_angles_queue = xQueueCreate(10, sizeof(robot_data_LegData));   // очередь для связи кинематика -> I2C
    g_queues.telemetry_queue  = xQueueCreate(1, sizeof(robot_data_Telemetry));  // очередь телеметрии
    g_queues.command_queue    = xQueueCreate(10, sizeof(robot_command));        // очередь команд (/api/power, /api/mode, /api/stop)
    g_queues.error_queue      = xQueueCreate(10, sizeof(robot_data_Alert));     // очередь аварийных событий

    // Общая шина I2C_NUM_0 (PCA9685 0x40/0x41 + два датчика VL53L0X 0x30/0x31)
    i2c_master_bus_config_t bus_config = {
        .i2c_port = I2C_HOST,
        .sda_io_num = I2C_SDA_GPIO,
        .scl_io_num = I2C_SCL_GPIO,
        .clk_source = I2C_CLK_SRC_DEFAULT,
        .glitch_ignore_cnt = 7,
        .flags = { .enable_internal_pullup = true },
    };
    ESP_ERROR_CHECK(i2c_new_master_bus(&bus_config, &g_i2c_bus_handle));

    start_server(g_queues.command_queue,
                 g_queues.telemetry_queue,
                 g_queues.joystick_queue,
                 g_queues.error_queue);

    // Задача световой индикации (save_indication.c) и событий телеметрии/алертов сервера
    xTaskCreatePinnedToCore(indication_telemetry_task, "indication_task", 4096, NULL, 4, NULL, 0);

    // Задача опроса двух ИК-датчиков расстояния VL53L0X (0x30, 0x31)
    xTaskCreatePinnedToCore(distance_sensors_task, "vl53l0x_task", 4096, NULL, 4, NULL, 0);

    // Задача кинематики и ходьбы (берёт команды и джойстик из очередей сервера)
    xTaskCreatePinnedToCore(walk_task, "walk_task", 8192, NULL, 5, NULL, 1);
}
