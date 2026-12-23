#include "server.h"
#include <string.h>
#include <stdio.h>
#include <stdbool.h>
#include <ctype.h>
#include <esp_wifi.h>
#include <esp_event.h>
#include <nvs_flash.h>
#include <esp_http_server.h>
#include <esp_random.h>
#include "../../robotCommand.h"
#include "data.pb.h"
#include "pb_encode.h"
#include "pb_decode.h"
#include <freertos/queue.h>
#include <freertos/task.h>
#include<esp_log.h>
// #include "protobuf.h"


static void wifi_init_softap();
static esp_err_t register_endpoints(httpd_handle_t server);
static esp_err_t root_get_handler(httpd_req_t *req);
static esp_err_t api_power_post_handler(httpd_req_t *req);
static esp_err_t api_mode_post_handler(httpd_req_t *req);
static esp_err_t api_stop_post_handler(httpd_req_t *req);
static esp_err_t cors_options_handler(httpd_req_t *req);
static esp_err_t ws_post_handshake_cb(httpd_req_t *req);
static esp_err_t ws_handler(httpd_req_t *req);
static bool extract_query_param(httpd_req_t *req, const char *key, char *out, size_t out_len);
#define SERVER_ENABLE_MOCK_SENDER 0

#if SERVER_ENABLE_MOCK_SENDER
static robot_data_Telemetry create_mock_telemetry(bool include_broken_leg);
static robot_data_Alert create_mock_alert(void);
static void mock_sender_task(void *arg);
#endif


extern const uint8_t index_html_start[] asm("_binary_index_html_gz_start");
extern const uint8_t index_html_end[]   asm("_binary_index_html_gz_end");

QueueHandle_t _command_queue;
QueueHandle_t _telemetry_queue;
QueueHandle_t _joystick_queue;
QueueHandle_t _alert_queue;


#define WS_MAX_FRAME_SIZE 256
#define TELEMETRY_SEND_INTERVAL_MS 200
#define ALERT_SEND_INTERVAL_MS 30000
#define BROKEN_LEG_INTERVAL_MS 30000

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

void start_server(QueueHandle_t command_queue, QueueHandle_t telemetry_queue, QueueHandle_t joystick_queue, QueueHandle_t alert_queue) {
    esp_err_t ret = nvs_flash_init();
    if (ret == ESP_ERR_NVS_NO_FREE_PAGES || ret == ESP_ERR_NVS_NEW_VERSION_FOUND) {
      ESP_ERROR_CHECK(nvs_flash_erase());
      ret = nvs_flash_init();
    }
    ESP_ERROR_CHECK(ret);
    _command_queue = command_queue;
    _telemetry_queue = telemetry_queue;
    _joystick_queue = joystick_queue;
    _alert_queue = alert_queue;

    wifi_init_softap();
    printf("Wi-Fi Access Point 'Hexapod_Test' started!\n");

    httpd_config_t config = HTTPD_DEFAULT_CONFIG();
    
    config.core_id = 0;
    config.task_priority = SERVER_TASK_PRIORITY;
    config.stack_size = 16 * 1024;
    config.max_uri_handlers = 8;
    config.max_open_sockets = 7; 
    config.server_port = SERVER_PORT;
    config.uri_match_fn = httpd_uri_match_wildcard;

    httpd_handle_t server = NULL;

    if (httpd_start(&server, &config) == ESP_OK) {
        register_endpoints(server);
#if SERVER_ENABLE_MOCK_SENDER
        xTaskCreate(mock_sender_task, "mock_sender_task", 4096, NULL, SERVER_TASK_PRIORITY - 1, NULL);
#endif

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

static esp_err_t ws_post_handshake_cb(httpd_req_t *req) {
    g_httpd_handle = req->handle;
    g_ws_client_fd = httpd_req_to_sockfd(req);
    ESP_LOGI("WS", "Client connected, fd = %d", g_ws_client_fd);
    return ESP_OK;
}

static esp_err_t ws_handler(httpd_req_t *req) {
    if (req->method == HTTP_GET) {
        return ws_post_handshake_cb(req);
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

    if (ws_pkt.type == HTTPD_WS_TYPE_TEXT) {
        if (ws_pkt.len == 4 && memcmp(ws_rx_buf, "ping", 4) == 0) {
            static const char pong_payload[] = "pong";
            httpd_ws_frame_t pong_pkt = {
                .final      = true,
                .fragmented = false,
                .type       = HTTPD_WS_TYPE_TEXT,
                .payload    = (uint8_t *)pong_payload,
                .len        = sizeof(pong_payload) - 1
            };
            httpd_ws_send_frame(req, &pong_pkt);
        }
        return ESP_OK;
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
    set_cors_headers(req);

    if (_joystick_queue != NULL) {
        robot_data_Joystick zero_joy = robot_data_Joystick_init_zero;
        xQueueOverwrite(_joystick_queue, &zero_joy);
    }
    if (_command_queue != NULL) {
        robot_command command = {
            .type = POWER_ON,
            .param = 0
        };
        xQueueSend(_command_queue, &command, pdMS_TO_TICKS(100));
        power_mode = 0;
    }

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
        .is_websocket = true,
        .ws_post_handshake_cb = ws_post_handshake_cb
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
    httpd_resp_set_hdr(req, "Content-Encoding", "gzip");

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


#if SERVER_ENABLE_MOCK_SENDER
static float rand_float(float min_val, float max_val) {
    float norm = (float)(esp_random() & 0xFFFF) / 65535.0f;
    return min_val + norm * (max_val - min_val);
}

static robot_data_LegData create_mock_leg(bool is_working) {
    robot_data_LegData leg = robot_data_LegData_init_zero;
    leg.coxa_angle  = rand_float(-45.0f, 45.0f);
    leg.femur_angle = rand_float(-60.0f, 60.0f);
    leg.tibia_angle = rand_float(-90.0f, 90.0f);
    leg.is_working  = is_working;
    return leg;
}

static robot_data_Telemetry create_mock_telemetry(bool include_broken_leg) {
    robot_data_Telemetry pkt = robot_data_Telemetry_init_zero;
    int broken_leg_idx = include_broken_leg ? (int)(esp_random() % 6) : -1;

    pkt.pitch              = rand_float(-15.0f, 15.0f);
    pkt.roll               = rand_float(-15.0f, 15.0f);
    pkt.floor_height       = rand_float(5.0f, 20.0f);
    pkt.is_powered         = (power_mode != 0);
    pkt.battery_percentage = rand_float(20.0f, 100.0f);
    pkt.current_walk_mode  = (uint32_t)(walk_mode != WALK_MODE_UNDEFINED ? walk_mode : (1 + (esp_random() % 3)));

    pkt.has_left_front    = true;
    pkt.left_front        = create_mock_leg(broken_leg_idx != 0);
    pkt.has_left_middle   = true;
    pkt.left_middle       = create_mock_leg(broken_leg_idx != 1);
    pkt.has_left_back     = true;
    pkt.left_back         = create_mock_leg(broken_leg_idx != 2);
    pkt.has_right_front   = true;
    pkt.right_front       = create_mock_leg(broken_leg_idx != 3);
    pkt.has_right_middle  = true;
    pkt.right_middle      = create_mock_leg(broken_leg_idx != 4);
    pkt.has_right_back    = true;
    pkt.right_back        = create_mock_leg(broken_leg_idx != 5);

    return pkt;
}

typedef struct {
    uint32_t code;
    const char *message;
} mock_alert_t;

static const mock_alert_t MOCK_ALERTS[] = {
    {101, "Servo ML: Overheat (58C)"},
    {102, "Battery voltage drop detected"},
    {103, "I2C bus timeout on PCA9685"},
    {104, "Leg RR: Position limit reached"},
    {105, "IMU MPU6050 drift warning"}
};

static bool encode_string_cb(pb_ostream_t *stream, const pb_field_t *field, void * const *arg) {
    const char *str = (const char *)(*arg);
    if (str == NULL) {
        return true;
    }
    if (!pb_encode_tag_for_field(stream, field)) {
        return false;
    }
    return pb_encode_string(stream, (const uint8_t *)str, strlen(str));
}

static robot_data_Alert create_mock_alert(void) {
    size_t idx = esp_random() % (sizeof(MOCK_ALERTS) / sizeof(MOCK_ALERTS[0]));
    const mock_alert_t *mock = &MOCK_ALERTS[idx];

    robot_data_Alert alert = robot_data_Alert_init_zero;
    alert.code = mock->code;
    alert.message.funcs.encode = encode_string_cb;
    alert.message.arg = (void *)mock->message;
    return alert;
}
#endif

static void ws_async_send_telemetry_worker(void *arg) {
    if (g_httpd_handle == NULL || g_ws_client_fd < 0 || _telemetry_queue == NULL) {
        return;
    }

    robot_data_ServerMessage msg = robot_data_ServerMessage_init_zero;
    msg.which_payload = robot_data_ServerMessage_telemetry_tag;
    if (xQueuePeek(_telemetry_queue, &msg.payload.telemetry, 0) != pdTRUE) {
        return;
    }

    pb_ostream_t stream = pb_ostream_from_buffer(ws_tx_buf, sizeof(ws_tx_buf));
    if (!pb_encode(&stream, robot_data_ServerMessage_fields, &msg)) {
        return;
    }

    httpd_ws_frame_t ws_pkt = {
        .final      = true,
        .fragmented = false,
        .type       = HTTPD_WS_TYPE_BINARY,
        .payload    = ws_tx_buf,
        .len        = stream.bytes_written
    };

    // Если клиент отвалился без CLOSE-фрейма, сбрасываем дескриптор
    if (httpd_ws_send_frame_async(g_httpd_handle, g_ws_client_fd, &ws_pkt) != ESP_OK) {
        g_ws_client_fd = -1;
    }
}

static void ws_async_send_alert_worker(void *arg) {
    if (g_httpd_handle == NULL || g_ws_client_fd < 0 || _alert_queue == NULL) {
        return;
    }

    robot_data_ServerMessage msg = robot_data_ServerMessage_init_zero;
    msg.which_payload = robot_data_ServerMessage_alert_tag;
    if (xQueueReceive(_alert_queue, &msg.payload.alert, 0) != pdTRUE) {
        return;
    }

    pb_ostream_t stream = pb_ostream_from_buffer(ws_tx_buf, sizeof(ws_tx_buf));
    if (!pb_encode(&stream, robot_data_ServerMessage_fields, &msg)) {
        return;
    }

    httpd_ws_frame_t ws_pkt = {
        .final      = true,
        .fragmented = false,
        .type       = HTTPD_WS_TYPE_BINARY,
        .payload    = ws_tx_buf,
        .len        = stream.bytes_written
    };

    if (httpd_ws_send_frame_async(g_httpd_handle, g_ws_client_fd, &ws_pkt) != ESP_OK) {
        g_ws_client_fd = -1;
    }
}

void server_trigger_telemetry_send(void) {
    if (g_httpd_handle != NULL && g_ws_client_fd >= 0) {
        httpd_queue_work(g_httpd_handle, ws_async_send_telemetry_worker, NULL);
    }
}

void server_trigger_alert_send(void) {
    if (g_httpd_handle != NULL && g_ws_client_fd >= 0) {
        httpd_queue_work(g_httpd_handle, ws_async_send_alert_worker, NULL);
    }
}

#if SERVER_ENABLE_MOCK_SENDER
static void mock_sender_task(void *arg) {
    const uint32_t alert_every_n = ALERT_SEND_INTERVAL_MS / TELEMETRY_SEND_INTERVAL_MS;
    const uint32_t broken_leg_every_n = BROKEN_LEG_INTERVAL_MS / TELEMETRY_SEND_INTERVAL_MS;
    uint32_t alert_ticks = 0;
    uint32_t broken_leg_ticks = 0;

    while (1) {
        vTaskDelay(pdMS_TO_TICKS(TELEMETRY_SEND_INTERVAL_MS));

        broken_leg_ticks++;
        bool include_broken_leg = false;
        if (broken_leg_ticks >= broken_leg_every_n) {
            broken_leg_ticks = 0;
            include_broken_leg = true;
        }

        if (_telemetry_queue != NULL) {
            robot_data_Telemetry telemetry = create_mock_telemetry(include_broken_leg);
            xQueueOverwrite(_telemetry_queue, &telemetry);
            server_trigger_telemetry_send();
        }

        alert_ticks++;
        if (alert_ticks >= alert_every_n) {
            alert_ticks = 0;
            if (_alert_queue != NULL) {
                robot_data_Alert alert = create_mock_alert();
                xQueueSend(_alert_queue, &alert, 0);
                server_trigger_alert_send();
            }
        }
    }
}
#endif