#pragma once

#include <stdbool.h>
#include <stdint.h>
#include "driver/gpio.h"
#include "esp_err.h"

#ifdef __cplusplus
extern "C" {
#endif

// Пины платы световой индикации (слева от ESP32 + GPIO17 и GPIO13 для WS2812)
#define SAVE_IND_PIN_1      GPIO_NUM_25
#define SAVE_IND_PIN_2      GPIO_NUM_26
#define SAVE_IND_PIN_3      GPIO_NUM_27
#define SAVE_IND_PIN_4      GPIO_NUM_33
#define SAVE_IND_PIN_5      GPIO_NUM_32
#define SAVE_IND_PIN_6      GPIO_NUM_17
#define SAVE_IND_LED_GPIO   13
#define SAVE_IND_LED_COUNT  6

/**
 * @brief Инициализация GPIO-входов (с pull-up) и адресной ленты WS2812B (6 светодиодов).
 */
esp_err_t save_indication_init(void);

/**
 * @brief Опрос 6 цепей индикации и обновление светодиодов при изменении состояния.
 *
 * @param leg_working_out Опциональный массив из 6 bool: true = все 3 джампера на месте (LOW/ON),
 *                        false = обрыв/отключение (HIGH/OFF).
 * @param changed_mask_out Опциональная битовая маска (биты 0..5) ног, состояние которых изменилось.
 * @return true, если состояние хотя бы одной ноги изменилось.
 */
bool save_indication_poll(bool leg_working_out[SAVE_IND_LED_COUNT], uint8_t *changed_mask_out);

/**
 * @brief Получить последнее зафиксированное состояние работоспособности 6 ног.
 */
void save_indication_get_state(bool leg_working_out[SAVE_IND_LED_COUNT]);

#ifdef __cplusplus
}
#endif
