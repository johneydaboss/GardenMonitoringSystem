#ifndef CORE1_TASKS_H
#define CORE1_TASKS_H

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#define CORE0 0
#define CORE1 1


extern TaskHandle_t tH_DisplayStats;
void Core1TaskCreation();

#endif