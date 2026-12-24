/*
 * Copyright (c) 2026 GigaDevice Semiconductor Inc.
 *
 * SPDX-License-Identifier: Apache-2.0
 */

/*
 * USB core driver configuration for the GD32E51x USBHS library under Zephyr.
 * Replaces the example usb_conf.h, which pulls in a board BSP header.
 */

#ifndef USB_CONF_H
#define USB_CONF_H

#include <stdlib.h>
#include "gd32e51x.h"
#include "gd32e51x_rcu.h"
#include "gd32e51x_pmu.h"

/* The E51x USBHS core only has an on-chip full-speed PHY */
#define USE_USB_FS

#define OC_FS_PHY

/* USB FIFO size config, in 32-bit words; the total must fit the 1280-word FIFO RAM */
#define RX_FIFO_SIZE                          512U
#define TX0_FIFO_SIZE                         128U
#define TX1_FIFO_SIZE                         128U
#define TX2_FIFO_SIZE                         128U
#define TX3_FIFO_SIZE                         128U
#define TX4_FIFO_SIZE                         0U
#define TX5_FIFO_SIZE                         0U

#define USB_EMBEDDED_FS_PHY_ENABLED

/* #define USB_INTERNAL_DMA_ENABLED */
/* #define USB_DEDICATED_EP1_ENABLED */

#define USB_SOF_OUTPUT                        0U
#define USB_LOW_POWER                         0U

/* #define VBUS_SENSING_ENABLED */

/* #define USE_HOST_MODE */
#define USE_DEVICE_MODE
/* #define USE_OTG_MODE */

/* all variables and data structures during the transaction process should be 4-bytes aligned */
#if defined (__GNUC__)         /* GNU Compiler */
    #define __ALIGN_END __attribute__ ((aligned (4U)))
    #define __ALIGN_BEGIN
#else
    #define __ALIGN_END

    #if defined (__CC_ARM)     /* ARM Compiler */
        #define __ALIGN_BEGIN __align(4U)
    #elif defined (__ICCARM__) /* IAR Compiler */
        #define __ALIGN_BEGIN __attribute__ ((aligned (4U)))
    #elif defined (__TASKING__)/* TASKING Compiler */
        #define __ALIGN_BEGIN __align(4U)
    #endif /* __CC_ARM */
#endif /* __GNUC__ */

/* __packed keyword used to decrease the data type alignment to 1-byte */
#if defined (__GNUC__)         /* GNU Compiler */
    #ifndef __packed
        #define __packed __attribute__ ((__packed__))
    #endif
#elif defined (__TASKING__)    /* TASKING Compiler */
    #define __packed __unaligned
#endif /* __GNUC__ */

#endif /* USB_CONF_H */
