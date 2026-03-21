idf_component_register(
    SRCS "Core0Tasks.cpp" "Core1Tasks.cpp"
    INCLUDE_DIRS "."
    REQUIRES RTC ISR main
)