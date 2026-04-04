idf_component_register(
    SRCS "RTC_App.cpp" "RainMaker.cpp" "GardenStats.cpp" "main.cpp"
    INCLUDE_DIRS "."
    REQUIRES Tasks ISR esp_rainmaker rmaker_app_network nvs_flash esp-idf-lib__ds3231
)
