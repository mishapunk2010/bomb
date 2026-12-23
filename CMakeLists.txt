cmake_minimum_required(VERSION 3.13)
include(pico_sdk_import.cmake)
project(bomb C CXX ASM)
pico_sdk_init()

add_executable(bomb
    src/main.c
    src/lcd1602_i2c/lcd1602_i2c.c
    src/lcd1602_i2c/lcd1602_i2c.h
)

target_include_directories(bomb PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/src
)

target_link_libraries(bomb
    pico_stdlib
    hardware_i2c
)

pico_add_extra_outputs(bomb)