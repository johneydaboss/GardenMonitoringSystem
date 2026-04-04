#include "ISR.h"
#include "Core0Tasks.h"
#include "freertos/task.h"

//DS3231 RTC;

void IRAM_ATTR RTC_ISR(void* args){
    /*notify UpdateStats task in Core0*/
    xTaskNotifyFromISR(tH_UpdateStats,0,eIncrement,NULL);
    return;
}