#pragma once

#include <stdint.h>
#include <stdbool.h>
#include "esp_err.h"
#include "driver/i2c_master.h"
#include "driver/gpio.h"

#ifdef __cplusplus
extern "C" {
#endif

#define VL53L0X_DEFAULT_ADDR    0x29
#define VL53L0X_I2C_SPEED_HZ    100000
#define VL53L0X_OUT_OF_RANGE_MM 8190

typedef struct vl53l0x_dev_t *vl53l0x_handle_t;

/**
 * @brief Инициализация двух датчиков VL53L0X на общей шине I2C с разведением адресов через XSHUT.
 *
 * Последовательность:
 * 1. Оба XSHUT переводятся в LOW (сброс).
 * 2. Поднимается xshut_1 -> датчик 1 переназначается с 0x29 на addr_1 и инициализируется.
 * 3. Поднимается xshut_2 -> датчик 2 переназначается с 0x29 на addr_2 и инициализируется.
 *
 * @param bus_handle  Хэндл общей шины I2C master.
 * @param xshut_1     GPIO XSHUT первого датчика.
 * @param addr_1      Целевой 7-битный адрес первого датчика (например, 0x30).
 * @param out_dev_1   Выходной хэндл первого датчика (NULL при ошибке инициализации).
 * @param xshut_2     GPIO XSHUT второго датчика.
 * @param addr_2      Целевой 7-битный адрес второго датчика (например, 0x31).
 * @param out_dev_2   Выходной хэндл второго датчика (NULL при ошибке инициализации).
 * @return ESP_OK, если инициализирован хотя бы один датчик; иначе код ошибки.
 */
esp_err_t vl53l0x_init_pair(i2c_master_bus_handle_t bus_handle,
                            gpio_num_t xshut_1, uint8_t addr_1, vl53l0x_handle_t *out_dev_1,
                            gpio_num_t xshut_2, uint8_t addr_2, vl53l0x_handle_t *out_dev_2);

/**
 * @brief Задать калибровочное смещение расстояния в миллиметрах (прибавляется к валидному измерению).
 *
 * @param handle     Хэндл датчика VL53L0X.
 * @param offset_mm  Смещение в мм (например, +80 для +8 см).
 * @return ESP_OK при успехе.
 */
esp_err_t vl53l0x_set_offset_mm(vl53l0x_handle_t handle, int16_t offset_mm);

/**
 * @brief Выполнить одиночное измерение расстояния в миллиметрах.
 *
 * @param handle       Хэндл датчика VL53L0X.
 * @param distance_mm  Указатель для записи результата (мм).
 * @return ESP_OK при успешном чтении, ESP_ERR_TIMEOUT при таймауте измерения или код ошибки I2C.
 */
esp_err_t vl53l0x_read_range_mm(vl53l0x_handle_t handle, uint16_t *distance_mm);

/**
 * @brief Освободить ресурсы датчика и удалить устройство с шины I2C.
 */
esp_err_t vl53l0x_delete(vl53l0x_handle_t handle);

#ifdef __cplusplus
}
#endif
