cmake_minimum_required(VERSION 3.13)

include($ENV{PICO_SDK_PATH}/external/pico_sdk_import.cmake)

project(pemsz C CXX ASM)
set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)

pico_sdk_init()

add_executable(pemsz
    pemsy.c
    led.c
    lcd.c
    pwm.c
    encoder.c
    adc.c
    SPI.c
    transceiver.c
    rfm69c.c
)

pico_enable_stdio_usb(pemsz 1)
pico_add_extra_outputs(pemsz)

target_link_libraries(pemsz pico_stdlib hardware_pwm hardware_irq hardware_adc hardware_spi)
