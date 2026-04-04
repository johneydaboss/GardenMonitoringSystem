idf_component_register(
    SRCS "RTC_App.c"
    INCLUDE_DIRS "." 
    REQUIRES Tasks esp-idf-lib__ds3231
)