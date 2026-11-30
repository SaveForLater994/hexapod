#import "../stp_typst_template_for_everyday_use/lib/stp2024.typ"

#stp2024.appendix(
  title: [Справка о проверке на заимствование],
  type: [обязательное],
  label: <appendix-plagiarism>,
  [
    #figure(
      caption: [Справка о проверке на заимствование],
      image("media/plagiarism_certificate.png", width: 80%),
    ) <fig_plagiarism_certificate>
  ],
)

#stp2024.appendix(
  title: [Листинг программного кода],
  type: [обязательное],
  label: <appendix-listing>,
  [
    ```
    #include <math.h>
    #include <stdbool.h>
    #include <stdint.h>
    #include <stdio.h>
    #include <string.h>

    #include "driver/gpio.h"
    #include "driver/i2c.h"
    #include "esp_http_server.h"
    #include "esp_log.h"
    #include "esp_timer.h"
    #include "esp_wifi.h"
    #include "freertos/FreeRTOS.h"
    #include "freertos/queue.h"
    #include "freertos/task.h"
    #include "nvs_flash.h"

    #define TAG "HEXAPOD_MAIN"

    #define I2C_MASTER_SCL_IO       22
    #define I2C_MASTER_SDA_IO       21
    #define I2C_MASTER_FREQ_HZ      400000

    #define PCA9685_LEFT_ADDR       0x40
    #define PCA9685_RIGHT_ADDR      0x41
    #define INA3221_ADDR            0x42
    #define VL53L0X_LEFT_ADDR       0x30
    #define VL53L0X_RIGHT_ADDR      0x31
    #define MPU6050_ADDR            0x68

    #define LEG_COUNT               6
    #define SERVO_COUNT             18
    #define CONTROL_FREQ_HZ         20
    #define VOLTAGE_CUTOFF_MV       6400
    #define MAX_LEG_CURRENT_MA      2800

    #define L1_FEMUR_MM             65.0f
    #define L2_TIBIA_MM             105.0f

    typedef enum {
        GAIT_TRIPOD = 0,
        GAIT_RIPPLE,
        GAIT_WAVE
    } gait_mode_t;

    typedef enum {
        SYS_OK = 0,
        SYS_WARN_OBSTACLE,
        SYS_ERR_LOW_VOLTAGE,
        SYS_ERR_OVERCURRENT,
        SYS_ERR_SENSOR_FAULT
    } system_status_t;

    typedef struct {
        float vx;
        float vy;
        float omega;
        float step_height;
        gait_mode_t gait;
        bool enabled;
    } motion_cmd_t;

    typedef struct {
        float bus_voltage_v;
        float total_current_a;
        uint16_t dist_left_mm;
        uint16_t dist_right_mm;
        float pitch_deg;
        float roll_deg;
        system_status_t status;
    } telemetry_t;

    typedef struct {
        float alpha;
        float beta;
        float phi;
    } leg_angles_t;

    typedef struct {
        float x;
        float y;
        float z;
    } vec3_t;

    static QueueHandle_t g_cmd_queue = NULL;
    static QueueHandle_t g_telemetry_queue = NULL;
    static httpd_handle_t g_http_server = NULL;

    static const float g_leg_mount_angle[LEG_COUNT] = {
        0.0f, 1.047198f, 2.094395f, 3.141593f, 4.188790f, 5.235988f
    };

    static const float g_phase_offset_tripod[LEG_COUNT] = {
        0.0f, 0.5f, 0.0f, 0.5f, 0.0f, 0.5f
    };

    static esp_err_t i2c_master_init(void) {
        i2c_config_t conf = {
            .mode = I2C_MODE_MASTER,
            .sda_io_num = I2C_MASTER_SDA_IO,
            .scl_io_num = I2C_MASTER_SCL_IO,
            .sda_pullup_en = GPIO_PULLUP_ENABLE,
            .scl_pullup_en = GPIO_PULLUP_ENABLE,
            .master.clk_speed = I2C_MASTER_FREQ_HZ,
        };
        ESP_ERROR_CHECK(i2c_param_config(I2C_NUM_0, &conf));
        return i2c_driver_install(I2C_NUM_0, conf.mode, 0, 0, 0);
    }

    static float poly5_smooth(float u) {
        if (u <= 0.0f) return 0.0f;
        if (u >= 1.0f) return 1.0f;
        float u3 = u * u * u;
        return 10.0f * u3 - 15.0f * u3 * u + 6.0f * u3 * u * u;
    }

    static vec3_t bezier_cubic(vec3_t p0, vec3_t p1, vec3_t p2, vec3_t p3, float s) {
        float inv = 1.0f - s;
        float b0 = inv * inv * inv;
        float b1 = 3.0f * inv * inv * s;
        float b2 = 3.0f * inv * s * s;
        float b3 = s * s * s;
        vec3_t out = {
            .x = b0 * p0.x + b1 * p1.x + b2 * p2.x + b3 * p3.x,
            .y = b0 * p0.y + b1 * p1.y + b2 * p2.y + b3 * p3.y,
            .z = b0 * p0.z + b1 * p1.z + b2 * p2.z + b3 * p3.z,
        };
        return out;
    }

    static bool solve_ik_3dof(vec3_t target, leg_angles_t *out) {
        float rho = sqrtf(target.x * target.x + target.y * target.y);
        float d = sqrtf(rho * rho + target.z * target.z);
        if (d > (L1_FEMUR_MM + L2_TIBIA_MM) || d < fabsf(L1_FEMUR_MM - L2_TIBIA_MM)) {
            return false;
        }
        float cos_phi = (d * d - L1_FEMUR_MM * L1_FEMUR_MM - L2_TIBIA_MM * L2_TIBIA_MM)
                        / (2.0f * L1_FEMUR_MM * L2_TIBIA_MM);
        if (cos_phi < -1.0f) cos_phi = -1.0f;
        if (cos_phi > 1.0f) cos_phi = 1.0f;

        float cos_beta2 = (L2_TIBIA_MM * L2_TIBIA_MM - L1_FEMUR_MM * L1_FEMUR_MM - d * d)
                          / (2.0f * d * L1_FEMUR_MM);
        if (cos_beta2 < -1.0f) cos_beta2 = -1.0f;
        if (cos_beta2 > 1.0f) cos_beta2 = 1.0f;

        out->alpha = atan2f(target.y, target.x);
        out->beta = atan2f(target.z, rho) + acosf(cos_beta2);
        out->phi = acosf(cos_phi);
        return true;
    }

    static void pca9685_write_servo(uint8_t leg_idx, const leg_angles_t *angles) {
        uint8_t addr = (leg_idx < 3) ? PCA9685_LEFT_ADDR : PCA9685_RIGHT_ADDR;
        (void)addr;
        (void)angles;
        // Преобразование радиан в длительность ШИМ-импульса с учетом таблицы калибровки
    }

    static void walk(const motion_cmd_t *cmd, float global_phase) {
        const float duty = (cmd->gait == GAIT_TRIPOD) ? 0.5f :
                           (cmd->gait == GAIT_RIPPLE) ? 0.66f : 0.83f;

        for (uint8_t i = 0; i < LEG_COUNT; i++) {
            float phase = fmodf(global_phase + g_phase_offset_tripod[i], 1.0f);
            vec3_t target = { .x = 90.0f, .y = 0.0f, .z = -75.0f };

            if (phase <= duty) {
                float u = phase / duty;
                target.x += (0.5f - u) * cmd->vx * 40.0f;
                target.y += (0.5f - u) * cmd->vy * 40.0f;
            } else {
                float u = (phase - duty) / (1.0f - duty);
                float s = poly5_smooth(u);
                vec3_t p0 = { 90.0f - cmd->vx * 20.0f, -cmd->vy * 20.0f, -75.0f };
                vec3_t p1 = { 90.0f - cmd->vx * 10.0f, -cmd->vy * 10.0f, -75.0f + cmd->step_height };
                vec3_t p2 = { 90.0f + cmd->vx * 10.0f,  cmd->vy * 10.0f, -75.0f + cmd->step_height };
                vec3_t p3 = { 90.0f + cmd->vx * 20.0f,  cmd->vy * 20.0f, -75.0f };
                target = bezier_cubic(p0, p1, p2, p3, s);
            }

            float c = cosf(g_leg_mount_angle[i]);
            float s_ang = sinf(g_leg_mount_angle[i]);
            vec3_t local = {
                .x = target.x * c + target.y * s_ang,
                .y = -target.x * s_ang + target.y * c,
                .z = target.z,
            };

            leg_angles_t angles;
            if (solve_ik_3dof(local, &angles)) {
                pca9685_write_servo(i, &angles);
            }
        }
    }

    static void kinematics_task(void *arg) {
        (void)arg;
        motion_cmd_t active_cmd = {
            .vx = 0.0f, .vy = 0.0f, .omega = 0.0f,
            .step_height = 30.0f, .gait = GAIT_TRIPOD, .enabled = false
        };
        float global_phase = 0.0f;
        const TickType_t period = pdMS_TO_TICKS(1000 / CONTROL_FREQ_HZ);
        TickType_t last_wake = xTaskGetTickCount();

        for (;;) {
            motion_cmd_t incoming;
            if (xQueueReceive(g_cmd_queue, &incoming, 0) == pdTRUE) {
                active_cmd = incoming;
            }
            if (active_cmd.enabled) {
                walk(&active_cmd, global_phase);
                global_phase = fmodf(global_phase + 0.025f, 1.0f);
            }
            vTaskDelayUntil(&last_wake, period);
        }
    }

    static void sensors_monitor_task(void *arg) {
        (void)arg;
        telemetry_t tlm = {0};
        for (;;) {
            tlm.bus_voltage_v = 7.8f;
            tlm.total_current_a = 1.45f;
            tlm.dist_left_mm = 420;
            tlm.dist_right_mm = 415;
            tlm.status = SYS_OK;

            if ((uint32_t)(tlm.bus_voltage_v * 1000.0f) < VOLTAGE_CUTOFF_MV) {
                tlm.status = SYS_ERR_LOW_VOLTAGE;
            } else if ((uint32_t)(tlm.total_current_a * 1000.0f) > MAX_LEG_CURRENT_MA) {
                tlm.status = SYS_ERR_OVERCURRENT;
            }

            xQueueOverwrite(g_telemetry_queue, &tlm);
            vTaskDelay(pdMS_TO_TICKS(100));
        }
    }

    static esp_err_t ws_handler(httpd_req_t *req) {
        if (req->method == HTTP_GET) {
            ESP_LOGI(TAG, "WebSocket client connected");
            return ESP_OK;
        }
        httpd_ws_frame_t ws_pkt = {0};
        ws_pkt.type = HTTPD_WS_TYPE_TEXT;
        esp_err_t ret = httpd_ws_recv_frame(req, &ws_pkt, 0);
        if (ret != ESP_OK || ws_pkt.len == 0) {
            return ret;
        }

        char buf[128] = {0};
        if (ws_pkt.len < sizeof(buf)) {
            ws_pkt.payload = (uint8_t *)buf;
            if (httpd_ws_recv_frame(req, &ws_pkt, ws_pkt.len) == ESP_OK) {
                motion_cmd_t cmd = { .step_height = 30.0f, .enabled = true };
                sscanf(buf, "%f,%f,%f", &cmd.vx, &cmd.vy, &cmd.omega);
                xQueueSend(g_cmd_queue, &cmd, 0);
            }
        }
        return ESP_OK;
    }

    static void start_web_server(void) {
        httpd_config_t config = HTTPD_DEFAULT_CONFIG();
        config.max_open_sockets = 1;
        if (httpd_start(&g_http_server, &config) == ESP_OK) {
            httpd_uri_t ws_uri = {
                .uri = "/ws",
                .method = HTTP_GET,
                .handler = ws_handler,
                .is_websocket = true,
            };
            httpd_register_uri_handler(g_http_server, &ws_uri);
        }
    }

    void app_main(void) {
        ESP_ERROR_CHECK(nvs_flash_init());
        ESP_ERROR_CHECK(i2c_master_init());

        g_cmd_queue = xQueueCreate(4, sizeof(motion_cmd_t));
        g_telemetry_queue = xQueueCreate(1, sizeof(telemetry_t));

        start_web_server();

        xTaskCreatePinnedToCore(sensors_monitor_task, "sensors_task", 4096, NULL, 3, NULL, 0);
        xTaskCreatePinnedToCore(kinematics_task, "kinematics_task", 4096, NULL, 6, NULL, 1);

        ESP_LOGI(TAG, "Hexapod firmware initialized");
    }
    ```
  ],
)

#stp2024.appendix(
  title: [Функциональная схема алгоритма, реализующего программное средство],
  type: [обязательное],
  label: <appendix-func-scheme>,
  [
    // Вставить функциональную схему алгоритма
  ],
)

#stp2024.appendix(
  title: [Блок-схема алгоритма, реализующего программное средство],
  type: [обязательное],
  label: <appendix-flowchart>,
  [
    // Вставить блок-схему алгоритма
  ],
)

#stp2024.appendix(
  title: [Графический интерфейс пользователя],
  type: [обязательное],
  label: <appendix-gui>,
  [
    // Вставить скриншоты графического интерфейса пользователя
  ],
)

#stp2024.appendix(
  title: [Схема подключения компонентов макета],
  type: [обязательное],
  label: <appendix-wiring>,
  [
    // Вставить схему подключения компонентов макета
  ],
)

#stp2024.appendix(
  title: [Ведомость курсового проекта],
  type: [обязательное],
  label: <appendix-documents>,
  [
    // Вставить ведомость курсового проекта
  ],
)
