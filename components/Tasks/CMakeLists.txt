idf_component_register(
    SRCS "Core0Tasks.cpp"
    INCLUDE_DIRS "."
    REQUIRES RTC ISR MoistureSensor
)