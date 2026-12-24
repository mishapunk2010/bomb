cmake_minimum_required(VERSION 3.13)
include(pico_sdk_import.cmake)
project(bomb C CXX ASM)
pico_sdk_init()

add_library(keypad3x4 STATIC src/pico_keypad3x4/pico_keypad3x4.c)

add_executable(bomb
    src/main.c
    src/lcd1602_i2c/lcd1602_i2c.c
    src/lcd1602_i2c/lcd1602_i2c.h
    src/pico_keypad3x4/pico_keypad3x4.c
    src/pico_keypad3x4/pico_keypad3x4.h
)

target_include_directories(bomb PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/src
)

target_link_libraries(keypad3x4
    pico_stdlib
    hardware_timer
)

target_link_libraries(bomb
    pico_stdlib
    hardware_timer
    hardware_i2c
    keypad3x4
)


pico_add_extra_outputs(bomb)