# Eclipse ThreadX - ESP32-C6 Board Support Package Notice

## 1. Overview

This repository component contains the **Eclipse ThreadX Real-Time Operating System (RTOS) Board Support Package (BSP)** for the **Espressif ESP32-C6** microcontroller (RISC-V32 architecture).

---

## 2. Primary Project License

All original code written for this port is licensed under the **MIT License**.

```text
SPDX-License-Identifier: MIT

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
```

---

## 3. Copyright Declarations

* **Copyright (c) 2026 Eclipse ThreadX contributors**
* **Copyright (c) 2024 Microsoft Corporation**
* **Copyright (c) 2022-2026 Espressif Systems (Shanghai) CO LTD**

---

## 4. Third-Party Software Attributions

### A. Espressif Systems (ESP-IDF)

Portions of hardware memory map definitions, register base addresses, 2nd-stage bootloader application headers, and linker scripts are derived from or inspired by **Espressif Systems ESP-IDF**:

* **Upstream Source:** [Espressif ESP-IDF Repository](https://github.com/espressif/esp-idf)
* **License:** Apache License 2.0 (`SPDX-License-Identifier: Apache-2.0`)
* **Associated Files:**
  * [`platform/app_desc.c`](platform/app_desc.c) (derived from `esp_app_desc.c` / `esp_app_format.h`)
  * [`link.ld`](link.ld) (derived from `esp32c6.project.ld`)
  * [`include/esp32c6_example.h`](include/esp32c6_example.h) (hardware register definitions from `soc/reg_base.h`, `systimer_reg.h`, `intpri_reg.h`)

### B. Zephyr Project

Portions of the PLIC interrupt controller dispatch architecture and hardware trap handling patterns were inspired by the **Zephyr RTOS ESP32-C6 port**:

* **Upstream Source:** [Zephyr RTOS Repository](https://github.com/zephyrproject-rtos/zephyr)
* **License:** Apache License 2.0 (`SPDX-License-Identifier: Apache-2.0`)
* **Associated Files:**
  * [`platform/interrupt.c`](platform/interrupt.c) (inspired by Zephyr `intc_esp32c6.c`)
  * [`vectors.S`](vectors.S) (inspired by Zephyr RISC-V vector dispatch)

---

## 5. Apache License 2.0 Notice

For components derived under the Apache License, Version 2.0:

```text
Licensed under the Apache License, Version 2.0 (the "License");
you may not use this file except in compliance with the License.
You may obtain a copy of the License at

    http://www.apache.org/licenses/LICENSE-2.0

Unless required by applicable law or agreed to in writing, software
distributed under the License is distributed on an "AS IS" BASIS,
WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
See the License for the specific language governing permissions and
limitations under the License.
```
