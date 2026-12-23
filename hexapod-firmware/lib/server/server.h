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

void start_server(QueueHandle_t command_queue, QueueHandle_t telemetry_queue, QueueHandle_t joystick_command_queue, QueueHandle_t alert_queue);

void server_trigger_telemetry_send(void);
void server_trigger_alert_send(void);