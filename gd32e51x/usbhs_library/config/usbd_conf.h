/*
 * Copyright (c) 2026 GigaDevice Semiconductor Inc.
 *
 * SPDX-License-Identifier: Apache-2.0
 */

/*
 * USB device core sizing for the GD32E51x USBHS library under Zephyr.
 * The vendor class endpoint macros are omitted because no vendor class is built.
 */

#ifndef USBD_CONF_H
#define USBD_CONF_H

#include "usb_conf.h"

#define USBD_CFG_MAX_NUM                    1U
#define USBD_ITF_MAX_NUM                    1U

#define USB_STR_DESC_MAX_SIZE               255U

#define USB_STRING_COUNT                    4U

#endif /* USBD_CONF_H */
