# **************************************************************************
# Copyright (c) 2026 Eclipse ThreadX contributors
#
# This program and the accompanying materials are made available under the
# terms of the MIT License which is available at
# https://opensource.org/licenses/MIT.
#
# SPDX-License-Identifier: MIT
# **************************************************************************

cmake_minimum_required(VERSION 3.16)

# Set project name & language
project(esp32c6_threadx_example C ASM)

# Generate compile_commands.json for VS Code / IDE IntelliSense header resolution
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Locate ESP-IDF root directory for ROM linker scripts
# Can be set via -DESP_IDF_PATH=... or environment variable $ENV{IDF_PATH}
if(NOT DEFINED ESP_IDF_PATH)
    if(DEFINED ENV{IDF_PATH})
        set(ESP_IDF_PATH "$ENV{IDF_PATH}")
    else()
        set(ESP_IDF_PATH "C:/esp/v6.0.1/esp-idf" CACHE PATH "Path to ESP-IDF installation")
    endif()
endif()
file(TO_CMAKE_PATH "${ESP_IDF_PATH}" ESP_IDF_PATH)

if(NOT EXISTS "${ESP_IDF_PATH}/components/esp_rom/esp32c6/ld/esp32c6.rom.ld")
    message(WARNING "ESP-IDF ROM linker script not found at ${ESP_IDF_PATH}/components/esp_rom/esp32c6/ld/esp32c6.rom.ld. Verify ESP_IDF_PATH.")
endif()

# Include ThreadX user definitions
add_definitions(-DTX_INCLUDE_USER_DEFINE_FILE)

# Include directories
include_directories(
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${CMAKE_CURRENT_SOURCE_DIR}/../../../../../common/inc
    ${CMAKE_CURRENT_SOURCE_DIR}/../../inc
)

# Source files for platform bring-up
set(PLATFORM_SOURCES
    entry.S
    vectors.S
    tx_initialize_low_level.S
    platform/startup.c
    platform/console.c
    platform/app_desc.c
    platform/interrupt.c
    platform/systimer.c
    platform/gpio.c
    demo_threadx.c
)

# Generic ThreadX RV32 GNU Port Sources
set(THREADX_PORT_SOURCES
    ../../src/tx_thread_context_save.S
    ../../src/tx_thread_context_restore.S
    ../../src/tx_thread_interrupt_control.S
    ../../src/tx_thread_schedule.S
    ../../src/tx_thread_stack_build.S
    ../../src/tx_thread_system_return.S
    ../../src/tx_timer_interrupt.S
)

# Core ThreadX Sources
file(GLOB THREADX_CORE_SOURCES
    "../../../../../common/src/*.c"
)

# Executable target
add_executable(esp32c6_example.elf
    ${PLATFORM_SOURCES}
    ${THREADX_PORT_SOURCES}
    ${THREADX_CORE_SOURCES}
)

# Linker flags, memory script, and ESP32-C6 ROM symbol mapping
target_link_options(esp32c6_example.elf PRIVATE
    -T${CMAKE_CURRENT_SOURCE_DIR}/link.ld
    -T${ESP_IDF_PATH}/components/esp_rom/esp32c6/ld/esp32c6.rom.ld
    -T${ESP_IDF_PATH}/components/esp_rom/esp32c6/ld/esp32c6.rom.libgcc.ld
    -nostartfiles
    -Wl,-Map=esp32c6_example.map
)

# Post-build: generate Espressif bootloader image using esptool
find_package(Python3 REQUIRED COMPONENTS Interpreter)
add_custom_command(TARGET esp32c6_example.elf POST_BUILD
    COMMAND ${Python3_EXECUTABLE} -m esptool --chip esp32c6 elf2image -o esp32c6_example.bin esp32c6_example.elf
    COMMENT "Generating Espressif bootloader image esp32c6_example.bin using esptool"
)

# Set port for flashing (default usb for native USB-JTAG, override via -DPORT=COMx or -DPORT=usb)
set(PORT "usb" CACHE STRING "Serial COM Port or USB for ESP32-C6")

# Automated Flash Target: Flashes bootloader (0x0), partition table (0x8000), and ThreadX app (0x10000)
add_custom_target(flash
    COMMAND ${Python3_EXECUTABLE} -m esptool --chip esp32c6 -p ${PORT} write-flash 0x0 ${CMAKE_CURRENT_SOURCE_DIR}/bin/bootloader.bin 0x8000 ${CMAKE_CURRENT_SOURCE_DIR}/bin/partition-table.bin 0x10000 ${CMAKE_BINARY_DIR}/esp32c6_example.bin
    DEPENDS esp32c6_example.elf
    COMMENT "Flashing bootloader, partition table, and ThreadX app to ESP32-C6 on ${PORT}"
)
