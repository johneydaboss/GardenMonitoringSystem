#include "Arduino.h"
#include "Core0Tasks.h"
#include "Core1Tasks.h"
#include "ISR.h"
#include "esp_log.h"
#include "RainMaker.h"
#define RTC_INT_PIN 35

extern "C" void app_main()
{
    initArduino(); 
    
    RTC.begin();
    if(RTC.isConnected() == false)
    {
        ESP_LOGI("AppMain","%s\n","RTC NOT CONNECTED!");
    }else{
        ESP_LOGI("AppMain","%s\n","*** RTC DS3231 ***");
    }
    RTC.startClock();
    if(RTC.isRunning()){
        ESP_LOGI("AppMain","%s\n","RTC is running");	
    }else{
        ESP_LOGI("AppMain","%s\n","RTC is NOT running");        
    }

    RTC.clearAlarm1();
    RTC.enableAlarm1();
    RTC.disableAlarm2();
    RTC.setAlarm1(20);
    RTC.enableAlarmPin();
    
    RainMaker_Setup();
    Core0TaskCreation();
    Core1TaskCreation();
    attachInterrupt(digitalPinToInterrupt(35),RTC_ISR,FALLING);

    return;
}