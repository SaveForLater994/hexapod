#pragma once
#include <freertos/FreeRTOS.h>
#include <freertos/queue.h>
#include <string.h>
#include <esp_wifi.h>
#include <esp_event.h>
#include <nvs_flash.h>
#include <esp_http_server.h>



#define SERVER_PORT 80
#define MAX_URI_HANDLERS 8
#define SERVER_TASK_PRIORITY 5

void start_server(QueueHandle_t command_queue, QueueHandle_t telemetry_queue);
static void wifi_init_softap();
static esp_err_t register_endpoints(httpd_handle_t server);



 static esp_err_t root_get_handler(httpd_req_t *req);
static esp_err_t api_power_post_handler(httpd_req_t *req);
static esp_err_t api_mode_post_handler(httpd_req_t *req);
static esp_err_t api_battery_get_handler(httpd_req_t *req);
static esp_err_t ws_handler(httpd_req_t *req);