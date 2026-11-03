#include <string.h>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include <esp_system.h>
#include <esp_wifi.h>
#include <esp_event.h>
#include <esp_log.h>
#include <nvs_flash.h>
#include <esp_http_server.h>

// Указатели на встроенный HTML-файл
extern const uint8_t index_html_start[] asm("_binary_index_html_start");
extern const uint8_t index_html_end[]   asm("_binary_index_html_end");

// Обработчик выдачи HTML-страницы
static esp_err_t root_get_handler(httpd_req_t *req) {
    httpd_resp_set_type(req, "text/html");
    size_t size = (index_html_end - index_html_start);
    httpd_resp_send(req, (const char *)index_html_start, size);
    return ESP_OK;
}

// Настройка своей Wi-Fi точки доступа
static void wifi_init_softap(void) {
    esp_netif_init();
    esp_event_loop_create_default();
    esp_netif_create_default_wifi_ap();

    wifi_init_config_t cfg = WIFI_INIT_CONFIG_DEFAULT();
    esp_wifi_init(&cfg);

    wifi_config_t wifi_config = {
        .ap = {
            .ssid = "Hexapod_Test",
            .ssid_len = strlen("Hexapod_Test"),
            .password = "12345678",
            .max_connection = 1,
            .authmode = WIFI_AUTH_WPA2_PSK
        },
    };

    // WIFI_MODE_APSTA - режим точки доступа + клиент, нужно если воркер кинематики будет на сервере, а не на ESP32. Если воркер будет на ESP32, то можно использовать WIFI_MODE_AP
    esp_wifi_set_mode(WIFI_MODE_AP);
    esp_wifi_set_config(WIFI_IF_AP, &wifi_config);
    esp_wifi_start();
}

void app_main(void) {
    // 1. Инициализация памяти NVS (нужна для работы Wi-Fi)
    esp_err_t ret = nvs_flash_init();
    if (ret == ESP_ERR_NVS_NO_FREE_PAGES || ret == ESP_ERR_NVS_NEW_VERSION_FOUND) {
      ESP_ERROR_CHECK(nvs_flash_erase());
      ret = nvs_flash_init();
    }
    ESP_ERROR_CHECK(ret);

    // 2. Поднимаем Wi-Fi
    wifi_init_softap();
    printf("Wi-Fi Access Point 'Hexapod_Test' started!\n");

    // 3. Настраиваем и запускаем веб-сервер
    httpd_config_t config = HTTPD_DEFAULT_CONFIG();
    httpd_handle_t server = NULL;

    // Запускаем веб-сервер - контракты с эндпоинтами сервера
    if (httpd_start(&server, &config) == ESP_OK) {
        httpd_uri_t uri_root = {
            .uri       = "/",
            .method    = HTTP_GET,
            .handler   = root_get_handler,
            .user_ctx  = NULL
        };
        httpd_register_uri_handler(server, &uri_root);
        printf("Web server started successfully!\n");
    }
}