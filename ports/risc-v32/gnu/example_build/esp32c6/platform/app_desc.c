/***************************************************************************
 * SPDX-FileCopyrightText: 2022-2026 Espressif Systems (Shanghai) CO LTD
 * SPDX-FileCopyrightText: 2026 Eclipse ThreadX contributors
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *     http://www.apache.org/licenses/LICENSE-2.0
 **************************************************************************/

#include <stdint.h>

/*
 * Espressif 2nd-Stage Bootloader Application Description Header
 * Required by ESP32-C6 bootloader.bin to validate and boot the app partition.
 */

#define ESP_APP_DESC_MAGIC_WORD 0xABCD5432

typedef struct {
    uint32_t magic_word;        /* Magic word 0xABCD5432 */
    uint32_t secure_version;    /* Secure version */
    uint32_t reserv1[2];        /* Reserved */
    char version[32];           /* Application version */
    char project_name[32];      /* Project name */
    char time[16];              /* Compile time */
    char date[16];              /* Compile date */
    char idf_ver[32];           /* OS / Framework version */
    uint8_t app_elf_sha256[32]; /* SHA256 of ELF file */
    uint16_t min_efuse_blk_rev_full;
    uint16_t max_efuse_blk_rev_full;
    uint8_t mmu_page_size;
    uint8_t reserv3[3];
    uint32_t reserv2[18];
} esp_app_desc_t;

__attribute__((section(".rodata_desc"))) const esp_app_desc_t esp_app_desc = {
    .magic_word = ESP_APP_DESC_MAGIC_WORD,
    .secure_version = 0,
    .version = "1.0.0",
    .project_name = "esp32c6_threadx",
    .time = __TIME__,
    .date = __DATE__,
    .idf_ver = "Eclipse-ThreadX"
};
