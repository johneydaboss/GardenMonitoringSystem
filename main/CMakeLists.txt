idf_component_register(
    SRCS "RainMaker.cpp" "GardenStats.cpp" "main.cpp"
    INCLUDE_DIRS "."
    REQUIRES Tasks RTC ISR esp_rainmaker nvs_flash esp_wifi rmaker_app_network
)
