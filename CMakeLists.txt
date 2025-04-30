cmake_minimum_required(VERSION 3.28)

# BEGIN -- Stuff to be done BEFORE stating project
list(APPEND CMAKE_MODULE_PATH "${CMAKE_SOURCE_DIR}/cmake")
include(before_cmake_project__rpi_pico_sdk)
# END -- Stuff to be done BEFORE stating project

project(blinky C CXX ASM)
set(CMAKE_CXX_STANDARD 20)

add_subdirectory(x-esp-esp32-idf)
add_subdirectory(x-rpi-pico-csdk)
