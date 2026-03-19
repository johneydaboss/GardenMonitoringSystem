#include "Core0Tasks.h"
#include "esp_log.h"
#include "ISR.h"
TaskHandle_t tH_UpdateStats;


static void tF_UpdateStats(void* params){
    uint32_t u32_notification_val;
    while(1){
        xTaskNotifyWaitIndexed(0, 0x0, 0xFFFFFFFF,&u32_notification_val,pdMS_TO_TICKS(portMAX_DELAY));
        RTC.clearAlarm1();
        ESP_LOGI("UpdateStatsTask","%u\n",(unsigned int)RTC.getSeconds());
    }
    return;
}

void Core0TaskCreation(){
    xTaskCreatePinnedToCore((TaskFunction_t)tF_UpdateStats,"UpdateStatsTask",4096,(void*)0,1,&tH_UpdateStats,CORE0);
}