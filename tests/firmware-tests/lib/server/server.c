#include "server.h"
#include <string.h>
#include <esp_wifi.h>
#include <esp_event.h>
#include <nvs_flash.h>
#include <esp_http_server.h>


extern const uint8_t index_html_start[] asm("_binary_index_html_start");
extern const uint8_t index_html_end[]   asm("_binary_index_html_end");


void start_server(QueueHandle_t command_queue, QueueHandle_t telemetry_queue) {
    esp_err_t ret = nvs_flash_init();
    if (ret == ESP_ERR_NVS_NO_FREE_PAGES || ret == ESP_ERR_NVS_NEW_VERSION_FOUND) {
      ESP_ERROR_CHECK(nvs_flash_erase());
      ret = nvs_flash_init();
    }
    ESP_ERROR_CHECK(ret);

    wifi_init_softap();
    printf("Wi-Fi Access Point 'Hexapod_Test' started!\n");

    httpd_config_t config = HTTPD_DEFAULT_CONFIG();
    
    config.core_id = 0;
    config.task_priority = SERVER_TASK_PRIORITY;
    config.stack_size = 16 * 1024;
    config.max_uri_handlers = 8;
    config.max_open_sockets = 4; 
    config.server_port = 80;
    config.uri_match_fn = httpd_uri_match_wildcard;

    httpd_handle_t server = NULL;

    if (httpd_start(&server, &config) == ESP_OK) {
        register_endpoints(server);
        printf("Web server started successfully!\n");
    }
}




static esp_err_t api_power_post_handler(httpd_req_t *req) {
    // Stub for /api/power POST (payload: {"state": true})
    httpd_resp_sendstr(req, "{\"status\":\"ok\"}");
    return ESP_OK;
}

static esp_err_t api_mode_post_handler(httpd_req_t *req) {
    // Stub for /api/mode POST (payload: {"mode": "tripod"})
    httpd_resp_sendstr(req, "{\"status\":\"ok\"}");
    return ESP_OK;
}

static esp_err_t api_battery_get_handler(httpd_req_t *req) {
    // Stub for /api/battery GET
    httpd_resp_sendstr(req, "{\"voltage\":0.0}");
    return ESP_OK;
}

static esp_err_t ws_handler(httpd_req_t *req) {
    // Stub for WebSocket endpoint /ws
    if (req->method == HTTP_GET) {
        printf("Handshake done, the new connection was opened\n");
        return ESP_OK;
    }
    return ESP_OK;
}


static esp_err_t register_endpoints(httpd_handle_t server) {
    httpd_uri_t api_power = {
        .uri       = "/api/power",
        .method    = HTTP_POST,
        .handler   = api_power_post_handler,
        .user_ctx  = NULL
    };
    httpd_uri_t api_mode = {
        .uri       = "/api/mode",
        .method    = HTTP_POST,
        .handler   = api_mode_post_handler,
        .user_ctx  = NULL
    };
    httpd_uri_t api_battery = {
        .uri       = "/api/battery",
        .method    = HTTP_GET,
        .handler   = api_battery_get_handler,
        .user_ctx  = NULL
    };
    httpd_uri_t ws = {
        .uri       = "/ws",
        .method    = HTTP_GET,
        .handler   = ws_handler,
        .user_ctx  = NULL
        // .is_websocket = true
    };
    httpd_uri_t uri_root = {
        .uri       = "/*",
        .method    = HTTP_GET,
        .handler   = root_get_handler,
        .user_ctx  = NULL
    };

    httpd_register_uri_handler(server, &api_power);
    httpd_register_uri_handler(server, &api_mode);
    httpd_register_uri_handler(server, &api_battery);
    httpd_register_uri_handler(server, &ws);
    httpd_register_uri_handler(server, &uri_root);

    return ESP_OK;
}

static esp_err_t root_get_handler(httpd_req_t *req) {
    httpd_resp_set_type(req, "text/html");
    size_t size = (index_html_end - index_html_start);
    httpd_resp_send(req, (const char *)index_html_start, size);
    return ESP_OK;
}

static void wifi_init_softap() {
    esp_netif_init();
    esp_event_loop_create_default();
    esp_netif_create_default_wifi_ap();

    wifi_init_config_t cfg = WIFI_INIT_CONFIG_DEFAULT();
    esp_wifi_init(&cfg);

    wifi_config_t wifi_config = {
        .ap = {
            .ssid = "Hexapod_Test",
            .ssid_len = strlen("Hexapod_Test"),
            .password = "12345687",
            .max_connection = 4,
            .authmode = WIFI_AUTH_WPA2_PSK
        },
    };

    esp_wifi_set_mode(WIFI_MODE_AP);
    esp_wifi_set_config(WIFI_IF_AP, &wifi_config);
    esp_wifi_start();
}
