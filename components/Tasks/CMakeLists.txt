idf_component_register(
    SRCS "Core0Tasks.c" "Core1Tasks.c"
    INCLUDE_DIRS "."
    REQUIRES RTC_App main
)