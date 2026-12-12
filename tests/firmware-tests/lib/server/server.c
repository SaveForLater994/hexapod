#include "server.h"
#include <string.h>
#include <stdio.h>
#include <stdbool.h>
#include <ctype.h>
#include <esp_wifi.h>
#include <esp_event.h>
#include <nvs_flash.h>
#include <esp_http_server.h>
#include "../../robotCommand.h"
#include "data.pb.h"
#include "pb_encode.h"
#include "pb_decode.h"
#include <freertos/queue.h>
// #include "protobuf.h"


static void wifi_init_softap();
static esp_err_t register_endpoints(httpd_handle_t server);
static esp_err_t root_get_handler(httpd_req_t *req);
static esp_err_t api_power_post_handler(httpd_req_t *req);
static esp_err_t api_mode_post_handler(httpd_req_t *req);
static esp_err_t api_stop_post_handler(httpd_req_t *req);
static esp_err_t cors_options_handler(httpd_req_t *req);
static esp_err_t ws_handler(httpd_req_t *req);
static bool extract_query_param(httpd_req_t *req, const char *key, char *out, size_t out_len);


extern const uint8_t index_html_start[] asm("_binary_index_html_start");
extern const uint8_t index_html_end[]   asm("_binary_index_html_end");

QueueHandle_t _command_queue;
QueueHandle_t _telemetry_queue;
QueueHandle_t _joystick_queue; 


#define WS_MAX_FRAME_SIZE 256

static uint8_t ws_rx_buf[WS_MAX_FRAME_SIZE];
static uint8_t ws_tx_buf[WS_MAX_FRAME_SIZE];

static httpd_handle_t g_httpd_handle = NULL;
static volatile int g_ws_client_fd = -1;

typedef enum {
    WALK_MODE_UNDEFINED = 0,
    WALK_MODE_TRIPOD    = 1,
    WALK_MODE_WAVE      = 2,
    WALK_MODE_RIPPLE    = 3
} walk_mode_t;

int power_mode = 0;
int walk_mode = WALK_MODE_UNDEFINED; // 1 - tripod, 2 - wave, 3 - ripple, 0 - undefined

void start_server(QueueHandle_t command_queue, QueueHandle_t telemetry_queue, QueueHandle_t joystick_queue) {
    esp_err_t ret = nvs_flash_init();
    if (ret == ESP_ERR_NVS_NO_FREE_PAGES || ret == ESP_ERR_NVS_NEW_VERSION_FOUND) {
      ESP_ERROR_CHECK(nvs_flash_erase());
      ret = nvs_flash_init();
    }
    ESP_ERROR_CHECK(ret);
    _command_queue = command_queue;
    _telemetry_queue = telemetry_queue;
    _joystick_queue = joystick_queue;

    wifi_init_softap();
    printf("Wi-Fi Access Point 'Hexapod_Test' started!\n");

    httpd_config_t config = HTTPD_DEFAULT_CONFIG();
    
    config.core_id = 0;
    config.task_priority = SERVER_TASK_PRIORITY;
    config.stack_size = 16 * 1024;
    config.max_uri_handlers = 8;
    config.max_open_sockets = 4; 
    config.server_port = SERVER_PORT;
    config.uri_match_fn = httpd_uri_match_wildcard;

    httpd_handle_t server = NULL;

    if (httpd_start(&server, &config) == ESP_OK) {
        register_endpoints(server);

        printf("Web server started successfully!\n");
    }
}

static bool extract_query_param(httpd_req_t *req, const char *key, char *out, size_t out_len) {
    size_t qlen = httpd_req_get_url_query_len(req);
    if (qlen == 0 || qlen >= 128) {
        return false;
    }

    char query[128];
    if (httpd_req_get_url_query_str(req, query, sizeof(query)) != ESP_OK) {
        return false;
    }

    return httpd_query_key_value(query, key, out, out_len) == ESP_OK;
}

static void str_to_lower(char *s) {
    for (; *s; s++) {
        *s = (char)tolower((unsigned char)*s);
    }
}

static void set_cors_headers(httpd_req_t *req) {
    httpd_resp_set_hdr(req, "Access-Control-Allow-Origin", "*");
    httpd_resp_set_hdr(req, "Access-Control-Allow-Methods", "GET, POST, OPTIONS");
    httpd_resp_set_hdr(req, "Access-Control-Allow-Headers", "Content-Type");
}

// Обработчик preflight-запросов браузера (перед POST /api/*)
static esp_err_t cors_options_handler(httpd_req_t *req) {
    set_cors_headers(req);
    httpd_resp_set_status(req, "204 No Content");
    httpd_resp_send(req, NULL, 0);
    return ESP_OK;
}

static esp_err_t api_power_post_handler(httpd_req_t *req) {
    char value[16] = {0};
    set_cors_headers(req);
    httpd_resp_set_type(req, "application/json");

    if (!extract_query_param(req, "value", value, sizeof(value))) {
        httpd_resp_set_status(req, "400 Bad Request");
        httpd_resp_sendstr(req, "{\"error\":\"missing query parameter: value (on/off)\"}");
        return ESP_OK;
    }

    str_to_lower(value);

    int new_power_mode = -1;
    if (strcmp(value, "on") == 0) {
        new_power_mode = 1;
    } else if (strcmp(value, "off") == 0) {
        new_power_mode = 0;
    } else {
        httpd_resp_set_status(req, "400 Bad Request");
        httpd_resp_sendstr(req, "{\"error\":\"invalid value, expected on or off\"}");
        return ESP_OK;
    }

    robot_command command = {
        .type = POWER_ON,
        .param = new_power_mode
    };

    if (xQueueSend(_command_queue, &command, pdMS_TO_TICKS(100)) == pdTRUE) {
        power_mode = new_power_mode;
        printf("Power command sent: %s\n", value);
        const char *status = power_mode ? "{\"status\":\"on\"}" : "{\"status\":\"off\"}";
        httpd_resp_sendstr(req, status);
    } else {
        printf("Power command queue send failed\n");
        httpd_resp_set_status(req, "500 Internal Server Error");
        httpd_resp_sendstr(req, "{\"error\":\"queue full\"}");
    }

    return ESP_OK;
}

static esp_err_t api_mode_post_handler(httpd_req_t *req) {
    char mode[16] = {0};
    set_cors_headers(req);
    httpd_resp_set_type(req, "application/json");

    if (!extract_query_param(req, "mode", mode, sizeof(mode)) &&
        !extract_query_param(req, "value", mode, sizeof(mode))) {
        httpd_resp_set_status(req, "400 Bad Request");
        httpd_resp_sendstr(req, "{\"error\":\"missing query parameter: mode (tripod/wave/ripple)\"}");
        return ESP_OK;
    }

    str_to_lower(mode);

    walk_mode_t new_walk_mode = WALK_MODE_UNDEFINED;
    if (strcmp(mode, "tripod") == 0) {
        new_walk_mode = WALK_MODE_TRIPOD;
    } else if (strcmp(mode, "wave") == 0) {
        new_walk_mode = WALK_MODE_WAVE;
    } else if (strcmp(mode, "ripple") == 0) {
        new_walk_mode = WALK_MODE_RIPPLE;
    } else {
        httpd_resp_set_status(req, "400 Bad Request");
        httpd_resp_sendstr(req, "{\"error\":\"invalid mode, expected tripod, wave or ripple\"}");
        return ESP_OK;
    }

    robot_command command = {
        .type = CHANGE_WALK_TYPE,
        .param = (int)new_walk_mode
    };

    xQueueSend(_command_queue, &command, pdMS_TO_TICKS(100));
    walk_mode = (int)new_walk_mode;
    printf("Walk mode command sent: %s (%d)\n", mode, walk_mode);

    char resp[64];
    snprintf(resp, sizeof(resp), "{\"status\":\"ok\",\"mode\":\"%s\"}", mode);
    httpd_resp_sendstr(req, resp);

    return ESP_OK;
}

static esp_err_t ws_handler(httpd_req_t *req) {
    if (req->method == HTTP_GET) {
        g_httpd_handle = req->handle;
        g_ws_client_fd = httpd_req_to_sockfd(req);
        printf("WS client connected (fd=%d)\n", g_ws_client_fd);
        return ESP_OK;
    }

    httpd_ws_frame_t ws_pkt = {0};
    esp_err_t ret = httpd_ws_recv_frame(req, &ws_pkt, 0);
    if (ret != ESP_OK) {
        return ret;
    }

    if (ws_pkt.type == HTTPD_WS_TYPE_CLOSE) {
        g_ws_client_fd = -1;
        printf("WS client disconnected\n");
        return ESP_OK;
    }

    if (ws_pkt.len == 0) {
        return ESP_OK;
    }

    if (ws_pkt.len > WS_MAX_FRAME_SIZE) {
        printf("WS frame too large: %u bytes\n", (unsigned)ws_pkt.len);
        return ESP_ERR_NO_MEM;
    }

    ws_pkt.payload = ws_rx_buf;
    ret = httpd_ws_recv_frame(req, &ws_pkt, ws_pkt.len);
    if (ret != ESP_OK) {
        return ret;
    }

    if (ws_pkt.type == HTTPD_WS_TYPE_BINARY) {
        robot_data_Joystick joy = robot_data_Joystick_init_zero;
        pb_istream_t stream = pb_istream_from_buffer(ws_rx_buf, ws_pkt.len);

        if (pb_decode(&stream, robot_data_Joystick_fields, &joy)) {
            float joy_x = joy.has_position ? joy.position.X : 0.0f;
            float joy_y = joy.has_position ? joy.position.Y : 0.0f;
            float joy_z = joy.has_position ? joy.position.Z : 0.0f;
            float yaw = joy.yaw;
    

            printf("WS Joystick: pos=(x=%.2f, y=%.2f, z=%.2f), yaw=%.2f\n",
                   joy_x, joy_y, joy_z, yaw);

            if (_joystick_queue != NULL) {
                xQueueOverwrite(_joystick_queue, &joy);
            }
        } else {
            printf("WS nanopb decode failed: %s\n", PB_GET_ERROR(&stream));
        }
    }

    return ESP_OK;
}


static esp_err_t api_stop_post_handler(httpd_req_t *req) {
    // Mock for /api/stop POST
    set_cors_headers(req);
    httpd_resp_set_status(req, "200 OK");
    httpd_resp_set_type(req, "application/json");
    httpd_resp_sendstr(req, "{\"status\":\"ok\"}");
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
    httpd_uri_t api_stop = {
        .uri       = "/api/stop",
        .method    = HTTP_POST,
        .handler   = api_stop_post_handler,
        .user_ctx  = NULL
    };
    httpd_uri_t api_options = {
        .uri       = "/api/*",
        .method    = HTTP_OPTIONS,
        .handler   = cors_options_handler,
        .user_ctx  = NULL
    };
    httpd_uri_t ws = {
        .uri       = "/ws",
        .method    = HTTP_GET,
        .handler   = ws_handler,
        .user_ctx  = NULL,
        .is_websocket = true
    };
    httpd_uri_t uri_root = {
        .uri       = "/*",
        .method    = HTTP_GET,
        .handler   = root_get_handler,
        .user_ctx  = NULL
    };

    httpd_register_uri_handler(server, &api_power);
    httpd_register_uri_handler(server, &api_mode);
    httpd_register_uri_handler(server, &api_stop);
    httpd_register_uri_handler(server, &api_options);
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


static void ws_async_send_worker(void *arg) {
    if (g_httpd_handle == NULL || g_ws_client_fd < 0) {
        return;
    }
    robot_data_Telemetry pkt = robot_data_Telemetry_init_zero;
    xQueuePeek(_telemetry_queue, &pkt, 0);
    pb_ostream_t stream = pb_ostream_from_buffer(ws_tx_buf, sizeof(ws_tx_buf));
    if (!pb_encode(&stream, robot_data_Telemetry_fields, &pkt)) {
        return;
    }

    httpd_ws_frame_t ws_pkt = {
        .final   = true,
        .fragmented = false,
        .type    = HTTPD_WS_TYPE_BINARY,
        .payload = ws_tx_buf,
        .len     = stream.bytes_written
    };

    // Если клиент отвалился без CLOSE-фрейма, сбрасываем дескриптор
    if (httpd_ws_send_frame_async(g_httpd_handle, g_ws_client_fd, &ws_pkt) != ESP_OK) {
        g_ws_client_fd = -1;
    }
}


void server_trigger_telemetry_send(void) {
    if (g_httpd_handle != NULL && g_ws_client_fd >= 0) {
        httpd_queue_work(g_httpd_handle, ws_async_send_worker, NULL);
    }
}