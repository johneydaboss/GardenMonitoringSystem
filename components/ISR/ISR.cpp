#include "ISR.h"
#include "Core0Tasks.h"
#include "freertos/task.h"

//DS3231 RTC;

void RTC_ISR(){
    /*notify UpdateStats task in Core0*/
    xTaskNotifyFromISR(tH_UpdateStats,0,eIncrement,NULL);
    return;
}