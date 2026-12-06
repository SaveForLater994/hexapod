/* Working code sample for on-off indication, used to indicate servomotors.
 * we have 18 servomotors, 3 for 1 leg of hexapod, united them to 1 logic unit,
 * for schema look in the hardware directory. We connect 3 jumpers(for 3 servos)
 * in a daisy chain, and connected 1 small chain to the GND, then enable pull_up
 * on some GPIOs and connect 1 GPIO to 1 chain, if all jumpers are on their places,
 * we have LOW_LEVEL on GPIO, if something is unplugged - we have HIGH_LEVEL
 * and via that info we light up LEDs, 1 LED for each leg
 */



#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "esp_err.h"
#include "led_strip.h"

#define PIN_1 GPIO_NUM_25
#define PIN_2 GPIO_NUM_26
#define PIN_3 GPIO_NUM_27

#define PIN_4 GPIO_NUM_33
#define PIN_5 GPIO_NUM_32
#define PIN_6 GPIO_NUM_17
#define LED_GPIO   13
#define LED_COUNT  6

void app_main(void)
{
    gpio_config_t io_conf = {
        .pin_bit_mask = (1ULL << PIN_1) | (1ULL << PIN_2) | (1ULL << PIN_3) | (1ULL << PIN_4) | (1ULL << PIN_5) | (1ULL << PIN_6),
        .mode = GPIO_MODE_INPUT,
        .pull_up_en = GPIO_PULLUP_ENABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE
    };
    ESP_ERROR_CHECK(gpio_config(&io_conf));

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

    led_strip_handle_t led_strip = NULL;
    ESP_ERROR_CHECK(led_strip_new_rmt_device(&strip_config, &rmt_config, &led_strip));
    ESP_ERROR_CHECK(led_strip_clear(led_strip));

    const gpio_num_t pins[6] = { PIN_1, PIN_2, PIN_3, PIN_4, PIN_5, PIN_6 };
    int prev_state[6] = { -1, -1, -1, -1, -1, -1 };
    int curr_state[6] = { 0, 0, 0, 0, 0, 0 };

    while (1) {
        int changed = 0;

        for (int i = 0; i < 6; i++) {
            curr_state[i] = gpio_get_level(pins[i]);
            if (curr_state[i] != prev_state[i]) {
                changed = 1;
            }
        }

        if (changed) {
            printf("GPIO1:%s, GPIO2:%s, GPIO3:%s, GPIO4:%s, GPIO5:%s, GPIO6:%s \n",
                   (curr_state[0] == 0) ? "ON" : "OFF",
                   (curr_state[1] == 0) ? "ON" : "OFF",
                   (curr_state[2] == 0) ? "ON" : "OFF",
                   (curr_state[3] == 0) ? "ON" : "OFF",
                   (curr_state[4] == 0) ? "ON" : "OFF",
                   (curr_state[5] == 0) ? "ON" : "OFF");

            for (int i = 0; i < 6; i++) {
                uint8_t r = (curr_state[i] == 0) ? 0  : 50;
                uint8_t g = (curr_state[i] == 0) ? 50 : 0;

                ESP_ERROR_CHECK(led_strip_set_pixel(led_strip, i, r, g, 0));
                prev_state[i] = curr_state[i];
            }

            ESP_ERROR_CHECK(led_strip_refresh(led_strip));
        }
	//preventing bouncing
        vTaskDelay(pdMS_TO_TICKS(50));
    }
}
