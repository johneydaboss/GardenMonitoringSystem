#ifndef CORE1_TASKS_H
#define CORE1_TASKS_H

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#define CORE0 0
#define CORE1 1

#ifdef __cplusplus
extern "C"{
#endif

extern TaskHandle_t tH_DisplayStats;
void Core1TaskCreation();

#ifdef __cplusplus
}
#endif

#endif