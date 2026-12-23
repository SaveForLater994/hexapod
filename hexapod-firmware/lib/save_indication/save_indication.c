/* Working code sample for on-off indication, used to indicate servomotors.
 * we have 18 servomotors, 3 for 1 leg of hexapod, united them to 1 logic unit,
 * for schema look in the hardware directory. We connect 3 jumpers(for 3 servos)
 * in a daisy chain, and connected 1 small chain to the GND, then enable pull_up
 * on some GPIOs and connect 1 GPIO to 1 chain, if all jumpers are on their places,
 * we have LOW_LEVEL on GPIO, if something is unplugged - we have HIGH_LEVEL
 * and via that info we light up LEDs, 1 LED for each leg
 */

#include "save_indication.h"
#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "esp_err.h"
#include "led_strip.h"

#define PIN_1 SAVE_IND_PIN_1
#define PIN_2 SAVE_IND_PIN_2
#define PIN_3 SAVE_IND_PIN_3
#define PIN_4 SAVE_IND_PIN_4
#define PIN_5 SAVE_IND_PIN_5
#define PIN_6 SAVE_IND_PIN_6
#define LED_GPIO  SAVE_IND_LED_GPIO
#define LED_COUNT SAVE_IND_LED_COUNT

static const gpio_num_t s_pins[LED_COUNT] = { PIN_1, PIN_2, PIN_3, PIN_4, PIN_5, PIN_6 };
static led_strip_handle_t s_led_strip = NULL;
static int s_prev_state[LED_COUNT] = { -1, -1, -1, -1, -1, -1 };

esp_err_t save_indication_init(void)
{
    gpio_config_t io_conf = {
        .pin_bit_mask = (1ULL << PIN_1) | (1ULL << PIN_2) | (1ULL << PIN_3) |
                        (1ULL << PIN_4) | (1ULL << PIN_5) | (1ULL << PIN_6),
        .mode = GPIO_MODE_INPUT,
        .pull_up_en = GPIO_PULLUP_ENABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE
    };
    esp_err_t err = gpio_config(&io_conf);
    if (err != ESP_OK) {
        return err;
    }

    led_strip_config_t strip_config = {
        .strip_gpio_num = LED_GPIO,
        .max_leds = LED_COUNT,
        .led_model = LED_MODEL_WS2812,
        .flags = {
            .invert_out = 0,
        },
    };

    led_strip_rmt_config_t rmt_config = {
        .clk_src = RMT_CLK_SRC_DEFAULT,
        .resolution_hz = 10 * 1000 * 1000, // 10 МГц
        .flags = {
            .with_dma = 0,
        },
    };

    err = led_strip_new_rmt_device(&strip_config, &rmt_config, &s_led_strip);
    if (err != ESP_OK) {
        return err;
    }

    err = led_strip_clear(s_led_strip);
    if (err != ESP_OK) {
        return err;
    }

    for (int i = 0; i < LED_COUNT; i++) {
        s_prev_state[i] = -1;
    }

    return ESP_OK;
}

bool save_indication_poll(bool leg_working_out[SAVE_IND_LED_COUNT], uint8_t *changed_mask_out)
{
    int curr_state[LED_COUNT] = { 0 };
    uint8_t changed_mask = 0;

    for (int i = 0; i < LED_COUNT; i++) {
        curr_state[i] = gpio_get_level(s_pins[i]);
        if (curr_state[i] != s_prev_state[i]) {
            changed_mask |= (uint8_t)(1U << i);
        }
    }

    if (changed_mask != 0) {
        printf("GPIO1:%s, GPIO2:%s, GPIO3:%s, GPIO4:%s, GPIO5:%s, GPIO6:%s \n",
               (curr_state[0] == 0) ? "ON" : "OFF",
               (curr_state[1] == 0) ? "ON" : "OFF",
               (curr_state[2] == 0) ? "ON" : "OFF",
               (curr_state[3] == 0) ? "ON" : "OFF",
               (curr_state[4] == 0) ? "ON" : "OFF",
               (curr_state[5] == 0) ? "ON" : "OFF");

        for (int i = 0; i < LED_COUNT; i++) {
            uint8_t r = (curr_state[i] == 0) ? 0  : 50;
            uint8_t g = (curr_state[i] == 0) ? 50 : 0;

            if (s_led_strip != NULL) {
                ESP_ERROR_CHECK(led_strip_set_pixel(s_led_strip, i, r, g, 0));
            }
            s_prev_state[i] = curr_state[i];
        }

        if (s_led_strip != NULL) {
            ESP_ERROR_CHECK(led_strip_refresh(s_led_strip));
        }
    }

    if (leg_working_out != NULL) {
        for (int i = 0; i < LED_COUNT; i++) {
            leg_working_out[i] = (curr_state[i] == 0);
        }
    }

    if (changed_mask_out != NULL) {
        *changed_mask_out = changed_mask;
    }

    return changed_mask != 0;
}

void save_indication_get_state(bool leg_working_out[SAVE_IND_LED_COUNT])
{
    if (leg_working_out == NULL) {
        return;
    }

    for (int i = 0; i < LED_COUNT; i++) {
        int lvl = (s_prev_state[i] == -1) ? gpio_get_level(s_pins[i]) : s_prev_state[i];
        leg_working_out[i] = (lvl == 0);
    }
}
