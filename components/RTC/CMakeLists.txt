idf_component_register(
    SRCS "./src/DS3231.cpp" "./src/I2C_RTC.cpp"
    INCLUDE_DIRS "./src"
    REQUIRES "espressif__arduino-esp32"
)