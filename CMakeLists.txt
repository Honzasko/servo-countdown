cmake_minimum_required(VERSION 3.13)

include(pico_sdk_import.cmake)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

project(servo-countdown)

pico_sdk_init()

add_subdirectory(picostack)

add_executable(program program.cpp)

target_link_libraries(program pico_stdlib hardware_adc hardware_pwm hardware_clocks picostack)


pico_add_extra_outputs(program)
