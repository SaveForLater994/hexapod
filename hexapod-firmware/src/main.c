#include <stdio.h>
#include <freertos/FreeRTOS.h>
#include <freertos/queue.h>
#include <freertos/task.h>
#include<server.h>
#include <driver/i2c.h>
#include "esp_log.h"
#include "data.pb.h"


// Указатели на встроенный HTML-файл
#include"../robotCommand.h"

#define QUEUE_SIZE = 5



// typedef struct {
    
// } legs_data;

void app_main(void)
{
        
    QueueHandle_t joystick_data_queue = xQueueCreate(1, sizeof(robot_data_Joystick));//очередь для отображения команд с джойстика
    QueueHandle_t leg_angles_queue = xQueueCreate(10, sizeof(robot_data_LegData));//очередь для связи кинематика -> I2C датчики.
    QueueHandle_t telemetry_data_queue = xQueueCreate(1, sizeof(robot_data_Telemetry));//очередь для отображения телеметрии
    QueueHandle_t command_queue = xQueueCreate(10, sizeof(robot_command));
    QueueHandle_t error_queue = xQueueCreate(10, sizeof(robot_data_Alert));//очередь для отображения ошибок

    start_server(command_queue, telemetry_data_queue, joystick_data_queue);
    //i2c_init();
    //walk_task_init

   
}
