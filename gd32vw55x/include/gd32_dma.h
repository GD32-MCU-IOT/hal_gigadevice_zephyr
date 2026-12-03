/*
 * SPDX-License-Identifier: Apache-2.0
 */

#ifndef ZEPHYR_MODULES_HAL_GIGADEVICE_GD32VW55X_GD32_DMA_H_
#define ZEPHYR_MODULES_HAL_GIGADEVICE_GD32VW55X_GD32_DMA_H_

#include <gd32vw55x.h>

/* Vendor header assumes a single DMA instance; dma_gd32.c needs per-instance accessors. */
#undef DMA_INTF0
#undef DMA_INTF1
#undef DMA_INTC0
#undef DMA_INTC1
#undef DMA_CHCTL
#undef DMA_CHCNT
#undef DMA_CHPADDR
#undef DMA_CHM0ADDR
#undef DMA_CHM1ADDR
#undef DMA_CHFCTL

#define DMA_INTF0(dmax)              REG32((dmax) + 0x00U)
#define DMA_INTF1(dmax)              REG32((dmax) + 0x04U)
#define DMA_INTC0(dmax)              REG32((dmax) + 0x08U)
#define DMA_INTC1(dmax)              REG32((dmax) + 0x0CU)
#define DMA_CHCTL(dmax, channelx)    REG32(((dmax) + 0x10U) + 0x18U * (uint32_t)(channelx))
#define DMA_CHCNT(dmax, channelx)    REG32(((dmax) + 0x14U) + 0x18U * (uint32_t)(channelx))
#define DMA_CHPADDR(dmax, channelx)  REG32(((dmax) + 0x18U) + 0x18U * (uint32_t)(channelx))
#define DMA_CHM0ADDR(dmax, channelx) REG32(((dmax) + 0x1CU) + 0x18U * (uint32_t)(channelx))
#define DMA_CHM1ADDR(dmax, channelx) REG32(((dmax) + 0x20U) + 0x18U * (uint32_t)(channelx))
#define DMA_CHFCTL(dmax, channelx)   REG32(((dmax) + 0x24U) + 0x18U * (uint32_t)(channelx))

#endif /* ZEPHYR_MODULES_HAL_GIGADEVICE_GD32VW55X_GD32_DMA_H_ */
