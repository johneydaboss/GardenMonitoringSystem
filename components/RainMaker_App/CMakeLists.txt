idf_component_register(
    SRCS "RainMaker.c"
    INCLUDE_DIRS "." 
    REQUIRES Tasks esp_rainmaker rmaker_app_network nvs_flash 
)