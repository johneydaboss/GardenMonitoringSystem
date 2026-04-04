#include <esp_rmaker_core.h>
#include <esp_rmaker_standard_types.h>

typedef struct{
    esp_rmaker_device_t *device;
    esp_rmaker_param_t *timeParam;
    esp_rmaker_param_t *tempParam;
    esp_rmaker_param_t *humidityParam;
}gardenStats;

extern void RainMaker_Setup();
extern gardenStats st_garden_stats;

