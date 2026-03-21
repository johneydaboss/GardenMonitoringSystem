#include "Core1Tasks.h"
#include "Core0Tasks.h"
#include "GardenStats.h"

TaskHandle_t tH_DisplayStats;


static void tF_DisplayStats(void *params)
{
    GardenStats st_Gardenstats;
    tm currTime;
    
    while(1){
        if (qH_StatsQueue == NULL){
            vTaskDelay(pdMS_TO_TICKS(200));
        }    
        else
        {
            xQueueReceive(qH_StatsQueue,&st_Gardenstats,portMAX_DELAY);
            currTime = st_Gardenstats.st_currTime;
            ESP_LOGI("tF_DisplayStats","%u : %u : %u\n",(unsigned int)currTime.tm_hour,(unsigned int)currTime.tm_min,(unsigned int)currTime.tm_sec);  
        }
    //wait for Q
    //read new stats
    //publish -> to lcd, webserver etc.. ? 
    }
}


void Core1TaskCreation(){
    xTaskCreatePinnedToCore((TaskFunction_t)tF_DisplayStats,"DisplayStatsTask",4096,(void*)0,1,&tH_DisplayStats,CORE1);
}