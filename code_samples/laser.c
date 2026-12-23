/*This code sample is for 2 laser range sensors(2 bc uni professor told
 * us to compare data from them and for increasing measurement system 
 * reliability. VL53LDK doesn't have soldering jumpers like in pca9685,
 * so we set address in programm and use XSHUT pins to turn 1 sensor off
 * while 2nd measure distance. Also during init, we calibrate sensors,
 * for more info, pls go to https://github.com/pkolt/vl53l0x-esp-idf
 */ 


#include <stdio.h>
#include <stdbool.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/i2c_master.h"
#include "esp_log.h"
#include "vl53l0x.h"

#define I2C_SDA_GPIO GPIO_NUM_21
#define I2C_SCL_GPIO GPIO_NUM_22
#define I2C_HOST     I2C_NUM_0

#define VL53L0X_1_I2C_ADDR         0x30
#define VL53L0X_2_I2C_ADDR         0x31
#define VL53L0X_1_XSHUT_GPIO       GPIO_NUM_16
#define VL53L0X_2_XSHUT_GPIO       GPIO_NUM_14
#define VL53L0X_POLL_MS            500
#define VL53L0X_RETRY_DELAY_MS     5000
#define VL53L0X_OFFSET_CALIB_MM    80
#define VL53L0X_OBSTACLE_MM        150
#define VL53L0X_DIFF_THRESHOLD_MM  150

static const char *TAG = "VL53L0X";

static i2c_master_bus_handle_t g_i2c_bus_handle = NULL;
static volatile bool g_obstacle_detected = false;
static volatile uint16_t g_vl53_dist_mm[2] = { VL53L0X_OUT_OF_RANGE_MM, VL53L0X_OUT_OF_RANGE_MM };

static void distance_sensors_run(void) {
    vl53l0x_handle_t sensor1 = NULL;
    vl53l0x_handle_t sensor2 = NULL;

    bool prev_obstacle = false;
    bool prev_mismatch = false;

    while (1) {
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

        bool mismatch = false;
        if (valid1 && valid2) {
            int diff = (int)d1 - (int)d2;
            if (diff < 0) diff = -diff;
            mismatch = (diff > VL53L0X_DIFF_THRESHOLD_MM);
        }
        if (mismatch && !prev_mismatch) {
            ESP_LOGI(TAG, "VL53L0X: расхождение показаний S1=%u мм, S2=%u мм", d1, d2);
        }
        prev_mismatch = mismatch;

        uint16_t min_dist = VL53L0X_OUT_OF_RANGE_MM;
        if (valid1 && d1 < min_dist) min_dist = d1;
        if (valid2 && d2 < min_dist) min_dist = d2;

        bool obstacle = (min_dist < VL53L0X_OBSTACLE_MM);
        g_obstacle_detected = obstacle;

        if (obstacle && !prev_obstacle) {
            ESP_LOGI(TAG, "VL53L0X: препятствие впереди (S1=%u мм, S2=%u мм)", d1, d2);
        }
        prev_obstacle = obstacle;

        vTaskDelay(pdMS_TO_TICKS(VL53L0X_POLL_MS));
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

    distance_sensors_run();
}
