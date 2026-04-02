#include "Core0Tasks.h"
#include "Core1Tasks.h"
#include "ISR.h"
#include "esp_log.h"
#include "RainMaker.h"
#include "driver/gpio.h"
#include <ds3231.h>

#define RTC_INT_PIN GPIO_NUM_35

#define CONFIG_I2C_SDA_PIN GPIO_NUM_21
#define CONFIG_I2C_SCL_PIN GPIO_NUM_22

extern "C" void app_main()
{
    i2c_dev_t i2c_rtc_device;
    /*Initialize i2c*/
    i2cdev_init();

    /*Create ds3231 descriptor*/
    ds3231_init_desc(&i2c_rtc_device, I2C_NUM_0, CONFIG_I2C_SDA_PIN, CONFIG_I2C_SCL_PIN);

   /* RTC.begin();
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
    */
   
    RainMaker_Setup();
    Core0TaskCreation();
    Core1TaskCreation();

    /*RTC Interrupt*/
    gpio_config_t rtc_int_pin {};
    rtc_int_pin.intr_type=GPIO_INTR_NEGEDGE;
    rtc_int_pin.mode=GPIO_MODE_INPUT;
    rtc_int_pin.pin_bit_mask = (1U<<RTC_INT_PIN);
    gpio_config(&rtc_int_pin);

    gpio_install_isr_service(0);
    gpio_isr_handler_add(RTC_INT_PIN,(gpio_isr_t)&RTC_ISR,(void*)NULL);
    
    return;
}