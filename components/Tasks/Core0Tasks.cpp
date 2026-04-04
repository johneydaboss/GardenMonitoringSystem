#include "Core0Tasks.h"
#include "RainMaker.h"
#include "RTC_App.h"

TaskHandle_t tH_UpdateStats;
QueueHandle_t qH_StatsQueue = NULL;

static void tF_UpdateStats(void* params){
    ESP_LOGI("Core0","Core0 Task started\n");
    uint32_t u32_notification_val;
    qH_StatsQueue = xQueueCreate(1, sizeof(GardenStats));
    while(1){
        GardenStats st_currentStats;
        xTaskNotifyWaitIndexed(0, 0x0, 0xFFFFFFFF,&u32_notification_val,portMAX_DELAY);
        ds3231_clear_alarm_flags(&i2c_rtc_device,DS3231_ALARM_1);
        ds3231_get_time(&i2c_rtc_device,&st_currentStats.st_currTime);
        xQueueSendToBack(qH_StatsQueue,&st_currentStats,portMAX_DELAY);
        ESP_LOGI("UpdateStatsTask","%u\n",(unsigned int)st_currentStats.st_currTime.tm_sec);
    }
    return;
}

void Core0TaskCreation(){
    xTaskCreatePinnedToCore((TaskFunction_t)tF_UpdateStats,"UpdateStatsTask",4096,(void*)0,1,&tH_UpdateStats,CORE0);
}