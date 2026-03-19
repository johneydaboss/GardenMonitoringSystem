#include <stdint.h>
#include "Arduino.h"

class MoistureSensor{
    public:
        MoistureSensor(uint16_t u16_dryVal, uint16_t u16_wetVal, uint8_t u8_inputPin);

        void SetDryVal(uint16_t u16_newVal);
        void SetWetVal(uint16_t u16_newVal);

        
        uint16_t GetDryVal();
        uint16_t GetWetVal();

        uint16_t ReadCurrentVal();

    private:        
        uint8_t u8_inputPin_;
        uint16_t u16_dryVal_;
        uint16_t u16_wetVal_;
};