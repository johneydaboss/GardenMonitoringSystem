#include "RTC_App.h"
#include "string.h"
#include "driver/gpio.h"
#include "time.h"

#include "Core0Tasks.h"
#include "freertos/task.h"

static gpio_num_t RTC_INT_PIN = GPIO_NUM_5;

static gpio_num_t CONFIG_I2C_SDA_PIN = GPIO_NUM_21;
static gpio_num_t CONFIG_I2C_SCL_PIN = GPIO_NUM_22;

i2c_dev_t i2c_rtc_device;

static void IRAM_ATTR RTC_ISR(void* args){
    /*notify UpdateStats task in Core0*/
    xTaskNotifyFromISR(tH_UpdateStats,0,eIncrement,NULL);
    return;
}

void RTC_Setup(){
    
    struct tm alarmTime;
    memset(&alarmTime,0,sizeof(alarmTime));

    ///*Initialize i2c*/
    i2cdev_init();

    /*Create ds3231 descriptor*/
    ds3231_init_desc(&i2c_rtc_device, I2C_NUM_0, CONFIG_I2C_SDA_PIN, CONFIG_I2C_SCL_PIN);
    
    /*Clear any alarms*/
    ds3231_disable_alarm_ints(&i2c_rtc_device,DS3231_ALARM_BOTH);
    ds3231_clear_alarm_flags(&i2c_rtc_device,DS3231_ALARM_BOTH);

    /*Set alarm 1*/
    alarmTime.tm_sec = 30;
    ds3231_set_alarm(&i2c_rtc_device, DS3231_ALARM_1, &alarmTime, DS3231_ALARM1_EVERY_SECOND, NULL, DS3231_ALARM2_EVERY_MIN);
    
    ///*Set Alarm Interrupts*/
    ds3231_enable_alarm_ints(&i2c_rtc_device, DS3231_ALARM_1);

    /*RTC Interrupt*/
    gpio_config_t rtc_int_pin;
    rtc_int_pin.intr_type=GPIO_INTR_NEGEDGE;
    rtc_int_pin.mode=GPIO_MODE_INPUT;
    rtc_int_pin.pull_up_en = GPIO_PULLUP_ENABLE;
    rtc_int_pin.pull_down_en = GPIO_PULLDOWN_DISABLE;
    rtc_int_pin.pin_bit_mask = (1ULL<<RTC_INT_PIN);
    gpio_config(&rtc_int_pin);

    gpio_install_isr_service(ESP_INTR_FLAG_IRAM);
    gpio_isr_handler_add(RTC_INT_PIN,RTC_ISR,(void*)RTC_INT_PIN);
    
    return;
}