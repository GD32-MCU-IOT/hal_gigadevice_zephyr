/*
 * SPDX-License-Identifier: Apache-2.0
 */

#ifndef ZEPHYR_MODULES_HAL_GIGADEVICE_GD32VW55X_H_
#define ZEPHYR_MODULES_HAL_GIGADEVICE_GD32VW55X_H_

#include <stdint.h>
#include <zephyr/sys/util_macro.h>

/* The vendor header only defines these when BIT() is not defined yet, which Zephyr already did. */
#ifndef BITS
#define BITS(start, end) ((0xFFFFFFFFUL << (start)) & (0xFFFFFFFFUL >> (31U - (uint32_t)(end))))
#endif
#ifndef GET_BITS
#define GET_BITS(regval, start, end) (((regval) & BITS((start), (end))) >> (start))
#endif

/* platform_def.h (pulled in by the vendor header) defines its own CONFIG_BOARD. */
#pragma push_macro("CONFIG_BOARD")
#undef CONFIG_BOARD
#include_next <gd32vw55x.h>
#undef CONFIG_BOARD
#pragma pop_macro("CONFIG_BOARD")

#endif /* ZEPHYR_MODULES_HAL_GIGADEVICE_GD32VW55X_H_ */
