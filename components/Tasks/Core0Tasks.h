#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#define CORE0 0
#define CORE1 1

void Core0TaskCreation();
extern TaskHandle_t tH_UpdateStats;


