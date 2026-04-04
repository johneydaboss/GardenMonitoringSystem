#ifndef CORE0_TASKS_H
#define CORE0_TASKS_H

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "esp_log.h"
#include "GardenStats.h"

#define CORE0 0
#define CORE1 1

#ifdef __cplusplus
extern "C"{
#endif

void Core0TaskCreation();
extern TaskHandle_t tH_UpdateStats;
extern QueueHandle_t qH_StatsQueue;

extern uint32_t interruptCtr;

#ifdef __cplusplus
}
#endif

#endif

