idf_component_register(
    SRCS "RainMaker.cpp" "GardenStats.cpp" "main.cpp"
    INCLUDE_DIRS "."
    REQUIRES Tasks ISR esp_rainmaker rmaker_app_network nvs_flash #esp_wifi
)
