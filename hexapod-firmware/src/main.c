#include "../lib/ik-tests.h"
#include "freertos/task.h"


typedef struct {
    servo_angles angles;
    void (*strategy)(servo_angles* angles, const leg_data* data);
    leg_data data;    

} walking_strategy;

void app_main() {
    walking_strategy strategy;
}