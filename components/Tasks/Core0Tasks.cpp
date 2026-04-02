#include "Core0Tasks.h"

TaskHandle_t tH_UpdateStats;
QueueHandle_t qH_StatsQueue = NULL;

uint32_t interruptCtr = 0;

static void tF_UpdateStats(void* params){
    uint32_t u32_notification_val;
    qH_StatsQueue = xQueueCreate(1, sizeof(GardenStats));
    while(1){
        GardenStats st_currentStats;
        xTaskNotifyWaitIndexed(0, 0x0, 0xFFFFFFFF,&u32_notification_val,portMAX_DELAY);
        //RTC.clearAlarm1();
        st_currentStats.st_currTime = (tm)0;//RTC.getDateTime();
        xQueueSendToBack(qH_StatsQueue,&st_currentStats,portMAX_DELAY);
        ESP_LOGI("UpdateStatsTask","%u\n",(unsigned int)st_currentStats.st_currTime.tm_sec);

        interruptCtr++;
    }
    return;
}

void Core0TaskCreation(){
    xTaskCreatePinnedToCore((TaskFunction_t)tF_UpdateStats,"UpdateStatsTask",4096,(void*)0,1,&tH_UpdateStats,CORE0);
}