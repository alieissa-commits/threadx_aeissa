# ESP32-C6 Eclipse ThreadX Bare-Metal Bring-Up Example

This example demonstrates a bare-metal Eclipse ThreadX kernel running directly on the **ESP32-C6-DevKitC-1** board (RISC-V 32-bit RV32IMAC CPU) without FreeRTOS or lwIP dependencies.

## Features Demonstrated
* CPU reset entry & Machine Trap Vector table setup (`entry.S`, `vectors.S`).
* Linker script memory mapping for ESP32-C6 internal SRAM (`link.ld`).
* Direct USB Serial/JTAG hardware FIFO console logging (`platform/console.c`).
* 100 Hz ThreadX kernel clock tick driven by ESP32-C6 hardware **SYSTIMER** Target 0 (`platform/systimer.c`).
* Interrupt Matrix & INTPRI/PLIC interrupt routing (`platform/interrupt.c`).
* ThreadX Multi-Thread validation application (`demo_threadx.c`):
  * **High-Priority Thread:** Periodic execution, sleep, queue sending, and LED toggle.
  * **Medium-Priority Thread:** Queue receiving & message processing.
  * **Low-Priority Thread:** Mutex contention testing.

---

## Build Instructions

Using CMake and Ninja with the ESP-IDF RISC-V toolchain (`riscv32-esp-elf-gcc`):

```powershell
# 1. Export ESP-IDF toolchain environment
. C:\esp\v6.0.1\esp-idf\export.ps1

# 2. Navigate to example directory
cd ports/risc-v32/gnu/example_build/esp32c6

# 3. Configure CMake with the ESP32-C6 toolchain file
cmake -B build -G Ninja -DCMAKE_TOOLCHAIN_FILE=cmake/esp32c6-toolchain.cmake .

# 4. Build the application binary
cmake --build build
```

The build produces:
* `build/esp32c6_example.elf`
* `build/esp32c6_example.bin`
* `build/esp32c6_example.map`

---

## Flashing to Physical ESP32-C6 Board

Connect your **ESP32-C6-DevKitC-1** board to your computer via USB. Identify your COM port (e.g., `COM7`).

Using `esptool` to flash the 2nd-stage bootloader, partition table, and ThreadX application image:

```powershell
esptool.py --chip esp32c6 -p COM7 -b 460800 write_flash 0x0 bin/bootloader.bin 0x8000 bin/partition-table.bin 0x10000 build/esp32c6_example.bin
```

Or using CMake's custom flash target:
```powershell
cmake --build build --target flash -DPORT=COM7
```

---

## Serial Monitoring

The ESP32-C6-DevKitC-1 board uses the on-chip **USB Serial/JTAG** controller for its USB connection. Serial monitoring connects directly to the native USB CDC port.

Open a serial terminal (e.g. `idf.py monitor -p COM7` or PuTTY / TeraTerm on `COM7`).

Expected serial output:
```text
======================================================
 Eclipse ThreadX Bare-Metal Bring-Up on ESP32-C6
======================================================
[ThreadX] Initializing ThreadX application objects...
[ThreadX] Application initialization complete. Starting kernel!
[ThreadX] High priority thread started.
[ThreadX] Medium priority thread started.
[ThreadX] Low priority thread started.
[ThreadX] Tick! High-priority thread counter: 1
[ThreadX] Queue message 1 received successfully by Mid thread.
[ThreadX] Tick! High-priority thread counter: 2
[ThreadX] Queue message 2 received successfully by Mid thread.
...
```

---

## Open-Source Attribution & Licensing

This BSP component is licensed under the **MIT License**. Third-party register definitions, memory layouts, and architectural patterns derived from Espressif ESP-IDF and Zephyr RTOS are licensed under the **Apache License 2.0**.

See **[`NOTICE.md`](NOTICE.md)** for full copyright declarations and attribution details.

