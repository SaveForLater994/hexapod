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
