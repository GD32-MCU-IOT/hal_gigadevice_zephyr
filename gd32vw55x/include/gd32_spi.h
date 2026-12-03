/*
 * SPDX-License-Identifier: Apache-2.0
 */

#ifndef ZEPHYR_MODULES_HAL_GIGADEVICE_GD32VW55X_GD32_SPI_H_
#define ZEPHYR_MODULES_HAL_GIGADEVICE_GD32VW55X_GD32_SPI_H_

#include <gd32vw55x.h>

/* Vendor header assumes a single SPI instance; spi_gd32.c needs per-instance accessors. */
#undef SPI_CTL0
#undef SPI_CTL1
#undef SPI_STAT
#undef SPI_DATA
#undef SPI_CRCPOLY
#undef SPI_RCRC
#undef SPI_TCRC

#define SPI_CTL0(spix)    REG32((spix) + 0x00U)
#define SPI_CTL1(spix)    REG32((spix) + 0x04U)
#define SPI_STAT(spix)    REG32((spix) + 0x08U)
#define SPI_DATA(spix)    REG32((spix) + 0x0CU)
#define SPI_CRCPOLY(spix) REG32((spix) + 0x10U)
#define SPI_RCRC(spix)    REG32((spix) + 0x14U)
#define SPI_TCRC(spix)    REG32((spix) + 0x18U)

#endif /* ZEPHYR_MODULES_HAL_GIGADEVICE_GD32VW55X_GD32_SPI_H_ */
