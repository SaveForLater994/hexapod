#include <stdio.h>
#include <freertos/FreeRTOS.h>
#include <freertos/queue.h>
#include <freertos/task.h>
#include<server.h>
#include <driver/i2c.h>
#include "esp_log.h"
// Указатели на встроенный HTML-файл
#define QUEUE_SIZE = 5

typedef struct {
    char data[22];
} ErrorData;


#define I2C_MASTER_SDA_IO           21    // Пин SDA
#define I2C_MASTER_SCL_IO           22    // Пин SCL
#define I2C_MASTER_NUM              0     // Номер аппаратного I2C порта
#define I2C_MASTER_FREQ_HZ          100000 // Частота шины (100 кГц для теста)

#define MPU6050_ADDR                0x68  // I2C адрес датчика
#define MPU6050_WHO_AM_I_REG        0x75  // Регистр идентификации

static const char *TAG = "MPU_PING";

void app_main(void)
{
    //Joystick data queue
    QueueHandle_t joystick_data_queue = xQueueCreate(1, sizeof(char[22]));
    QueueHandle_t telemetry_data_queue = xQueueCreate(10, sizeof(char[135]));
    QueueHandle_t leg_angles_queue = xQueueCreate(10, sizeof(char[16]));
    QueueHandle_t error_queue = xQueueCreate(10, sizeof(ErrorData));
    QueueHandle_t alert_queue = xQueueCreate(10, sizeof(char[22]));

    // start_server(error_queue, nullptr);

     i2c_config_t conf = {
        .mode = I2C_MODE_MASTER,
        .sda_io_num = I2C_MASTER_SDA_IO,
        .scl_io_num = I2C_MASTER_SCL_IO,
        .sda_pullup_en = GPIO_PULLUP_ENABLE,
        .scl_pullup_en = GPIO_PULLUP_ENABLE,
        .master.clk_speed = I2C_MASTER_FREQ_HZ,
    };
    i2c_param_config(I2C_MASTER_NUM, &conf);
    i2c_driver_install(I2C_MASTER_NUM, conf.mode, 0, 0, 0);

    ESP_LOGI(TAG, "Шина I2C запущена. Пингуем MPU6050...");
    while (1) {
    // 2. Запрос к регистру WHO_AM_I
    uint8_t reg_addr = MPU6050_WHO_AM_I_REG;
    uint8_t data = 0;
    
    esp_err_t ret = i2c_master_write_read_device(
        I2C_MASTER_NUM, 
        MPU6050_ADDR, 
        &reg_addr, 1, 
        &data, 1, 
        1000 / portTICK_PERIOD_MS
    );

    // 3. Анализ ответа
    if (ret == ESP_OK) {
        ESP_LOGI(TAG, "Ответ получен! WHO_AM_I = 0x%02X", data);
        if (data == 0x68) {
            ESP_LOGI(TAG, "Успех! Датчик полностью исправен, контакт в отверстиях надежный.");
        } else {
            ESP_LOGW(TAG, "Датчик на связи, но вернул ID 0x%02X (ожидалось 0x68).", data);
        }
    } else {
        ESP_LOGE(TAG, "Датчик молчит. Код: %s. Проверьте перекос платы датчика на штырьках.", esp_err_to_name(ret));
    }
    vTaskDelay(1000 / portTICK_PERIOD_MS);
}
}
