# Toolchain configuration for ESP32-C6 (RISC-V 32-bit RV32IMAC soft-float)
set(CMAKE_SYSTEM_NAME Generic)
set(CMAKE_SYSTEM_PROCESSOR risc-v32)
set(THREADX_ARCH "risc-v32")
set(THREADX_TOOLCHAIN "gnu")

# Set compiler executables supplied by ESP-IDF toolchain
set(CMAKE_C_COMPILER riscv32-esp-elf-gcc)
set(CMAKE_CXX_COMPILER riscv32-esp-elf-g++)
set(AS riscv32-esp-elf-as)
set(AR riscv32-esp-elf-ar)
set(OBJCOPY riscv32-esp-elf-objcopy)
set(OBJDUMP riscv32-esp-elf-objdump)
set(SIZE riscv32-esp-elf-size)

set(CMAKE_FIND_ROOT_PATH_MODE_PROGRAM NEVER)
set(CMAKE_FIND_ROOT_PATH_MODE_LIBRARY ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_INCLUDE ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_PACKAGE ONLY)

# Static library try compile target for cross-compiling without host linker defaults
set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)

# Target ISA flags for ESP32-C6:
# -march=rv32ima_zicsr: RISC-V 32-bit Integer, Multiply, Atomic, Zicsr extensions
# -mabi=ilp32: Standard 32-bit integer ABI (soft-float)
# -mcmodel=medany: Medium Any code model for far memory addresses
set(ARCH_FLAGS "-g -march=rv32ima_zicsr -mabi=ilp32 -mcmodel=medany -ffunction-sections -fdata-sections")

set(CMAKE_C_FLAGS "${ARCH_FLAGS}" CACHE INTERNAL "c compiler flags")
set(CMAKE_CXX_FLAGS "${ARCH_FLAGS}" CACHE INTERNAL "cxx compiler flags")
set(CMAKE_ASM_FLAGS "${ARCH_FLAGS} -D__ASSEMBLER__" CACHE INTERNAL "asm compiler flags")
set(CMAKE_EXE_LINKER_FLAGS "-Wl,--gc-sections" CACHE INTERNAL "linker flags")
