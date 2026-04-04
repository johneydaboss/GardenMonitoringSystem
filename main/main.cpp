#include "Core0Tasks.h"
#include "Core1Tasks.h"
#include "esp_log.h"
#include "RainMaker.h"
#include "RTC_App.h"


extern "C" void app_main()
{
   
    RainMaker_Setup();

    Core0TaskCreation();
    Core1TaskCreation();
    
    RTC_Setup();

    return;
}