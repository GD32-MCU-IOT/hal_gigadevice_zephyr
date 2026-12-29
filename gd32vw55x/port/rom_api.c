/*
 * SPDX-License-Identifier: Apache-2.0
 */

#include <zephyr/toolchain.h>
#include <rom_export.h>

/* ROM function table for the raw-flash API; init_rom.c (WiFi stack) overrides it. */
__weak struct rom_api_t *p_rom_api = (struct rom_api_t *)ROM_API_ARRAY_BASE;
