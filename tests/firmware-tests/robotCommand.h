#pragma once

typedef enum  {
    POWER_ON =1,
    CHANGE_WALK_TYPE =2
} command_type;

typedef struct{
    command_type type;
    int param;
} robot_command;