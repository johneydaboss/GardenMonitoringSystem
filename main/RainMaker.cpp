#include <esp_log.h>
#include "nvs_flash.h"

#include <esp_rmaker_core.h>
#include <esp_rmaker_standard_types.h>

#include "app_network.h"
//#include "app_insights.h"

#include "Core0Tasks.h"
#include "RainMaker.h"

static const char *TAG = "app_main";

void RainMaker_Setup(){
    
    /*AppDriverInit*/


    /* Initialize NVS. */
    esp_err_t err = nvs_flash_init();
    if (err == ESP_ERR_NVS_NO_FREE_PAGES || err == ESP_ERR_NVS_NEW_VERSION_FOUND) {
        ESP_ERROR_CHECK(nvs_flash_erase());
        err = nvs_flash_init();
    }
    
    ESP_ERROR_CHECK( err );

    /* Initialize Wi-Fi. Note that, this should be called before esp_rmaker_node_init()
     */
    app_network_init();
    
    /* Initialize the ESP RainMaker Agent.
     * Note that this should be called after app_network_init() but before app_network_start()
     * */
    esp_rmaker_config_t rainmaker_cfg = {
        .enable_time_sync = false,
    };

    /*Create Device Node*/
    esp_rmaker_node_t *node = esp_rmaker_node_init(&rainmaker_cfg, "ESP RainMaker Device", "GPIO-Device");
    if (!node) {
        ESP_LOGE(TAG, "Could not initialise node. Aborting!!!");
        vTaskDelay(5000/portTICK_PERIOD_MS);
        abort();
    }


    esp_rmaker_device_t *garden_data_device = esp_rmaker_device_create("GardenStatsDevice", NULL, NULL);
    //esp_rmaker_device_add_cb(garden_data_device, NULL, garden_read_cb);
    esp_rmaker_param_t *timeParam = esp_rmaker_param_create("currentTime", NULL, esp_rmaker_int(interruptCtr), PROP_FLAG_READ);
    esp_rmaker_param_add_ui_type(timeParam, ESP_RMAKER_UI_TEXT);
    esp_rmaker_device_add_param(garden_data_device, timeParam);


    esp_rmaker_node_add_device(node, garden_data_device);

    /* Start the ESP RainMaker Agent */
    esp_rmaker_start();

    /* Start the Wi-Fi.
     * If the node is provisioned, it will start connection attempts,
     * else, it will start Wi-Fi provisioning. The function will return
     * after a connection has been successfully established
     */
    err = app_network_start(POP_TYPE_RANDOM);
    if (err != ESP_OK) {
        ESP_LOGE(TAG, "Could not start Wifi. Aborting!!!");
        vTaskDelay(5000/portTICK_PERIOD_MS);
        abort();
    }
}