/*
 * SPDX-License-Identifier: Apache-2.0
 */

#ifndef ZEPHYR_MODULES_HAL_GIGADEVICE_GD32VW55X_GD32_ADC_H_
#define ZEPHYR_MODULES_HAL_GIGADEVICE_GD32VW55X_GD32_ADC_H_

#include <gd32vw55x.h>

/* Vendor mask is BITS(0,2), but SAMPTx fields are 4 bits wide (values up to 479.5 cycles = 8). */
#undef ADC_SAMPTX_SPTN
#define ADC_SAMPTX_SPTN    BITS(0, 3)

#undef ADC_CCTL
#define ADC_CCTL(adcx)     REG32((adcx) + 0x304U)

#endif /* ZEPHYR_MODULES_HAL_GIGADEVICE_GD32VW55X_GD32_ADC_H_ */
