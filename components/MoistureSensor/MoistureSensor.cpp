#include "MoistureSensor.h"

/*Object initialization*/
MoistureSensor::MoistureSensor(uint16_t u16_dryVal, uint16_t u16_wetVal, uint8_t u8_inputPin): u8_inputPin_(u8_inputPin), u16_dryVal_(u16_dryVal), u16_wetVal_(u16_wetVal){}

/*Update Dry value for calibration*/
void MoistureSensor::SetDryVal(uint16_t u16_newVal)
{
    u16_dryVal_ = u16_newVal;
}

/*Update Wet value for calibration*/
void MoistureSensor::SetWetVal(uint16_t u16_newVal)
{
    u16_wetVal_ = u16_newVal;
}

/*Read current calibrated dry val*/
uint16_t MoistureSensor::GetDryVal() { return u16_dryVal_; }

/*Read current calibrated wet val*/
uint16_t MoistureSensor::GetWetVal() { return u16_wetVal_; }

uint16_t MoistureSensor::ReadCurrentVal(){
    uint32_t u32_runningSum = 0;
    uint16_t u16_sensorAvg;

    for(int i = 0; i < 100; i++){
        u32_runningSum += 0;//analogRead(u8_inputPin_);
    }
    
    u16_sensorAvg = (u32_runningSum/100);
    return u16_sensorAvg;
}