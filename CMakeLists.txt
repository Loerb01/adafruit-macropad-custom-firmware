# Generated Cmake Pico project file

cmake_minimum_required(VERSION 3.13)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Initialise pico_sdk from installed location
# (note this can come from environment, CMake cache etc)

# == DO NOT EDIT THE FOLLOWING LINES for the Raspberry Pi Pico VS Code Extension to work ==
if(WIN32)
    set(USERHOME $ENV{USERPROFILE})
else()
    set(USERHOME $ENV{HOME})
endif()
set(sdkVersion 2.2.0)
set(toolchainVersion 14_2_Rel1)
set(picotoolVersion 2.2.0)
set(picoVscode ${USERHOME}/.pico-sdk/cmake/pico-vscode.cmake)
if (EXISTS ${picoVscode})
    include(${picoVscode})
endif()
# ====================================================================================
set(PICO_BOARD adafruit_macropad_rp2040 CACHE STRING "Board type")

# Pull in Raspberry Pi Pico SDK (must be before project)
include(pico_sdk_import.cmake)

project(kb C CXX ASM)

# Initialise the Raspberry Pi Pico SDK
pico_sdk_init()

# Add executable. Default name is the project name, version 0.1
add_executable(kb #${SOURCES}
    main.cpp
    sh1106.cpp
    usb_descriptors.c
    usbTasks.c
    keypadMode.cpp
)

add_subdirectory(pico-ws2812)
add_subdirectory(rp2040-rotary-encoder/driver)

pico_set_program_name(kb "kb")
pico_set_program_version(kb "0.1")

# Modify the below lines to enable/disable output over UART/USB
# pico_enable_stdio_uart(kb 0)
# pico_enable_stdio_usb(kb 1)

# Add the standard library to the build
target_link_libraries(kb
        pico_stdlib
        hardware_spi
        hardware_gpio
        pico-ws2812
        tinyusb_device
        tinyusb_board
        rp2040_rotary_encoder
)

# Add the standard include files to the build
target_include_directories(kb PUBLIC
        ${CMAKE_CURRENT_LIST_DIR}
        pico-ws2812
        blit-fonts
        rp2040-rotary-encoder/driver
)

pico_add_extra_outputs(kb)

