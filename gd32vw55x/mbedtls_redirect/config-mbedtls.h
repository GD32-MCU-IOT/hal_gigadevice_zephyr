/* SPDX-License-Identifier: Apache-2.0
 *
 * Config-file redirect for the vendored, cut-down mbedtls (MSDK/mbedtls).
 *
 * Zephyr's mbedTLS module (modules/crypto/mbedtls) globally defines
 * MBEDTLS_CONFIG_FILE="config-mbedtls.h" via its interface library. When the
 * official mbedTLS is enabled, that define would otherwise pull the official
 * 4.x config into the vendored headers and trip their check_config.h
 * prerequisites (the vendored subset has no SSL/X509/ECDHE-RSA support).
 *
 * This directory is added as a PRIVATE include path of the hal_gigadevice
 * library (and lands ahead of the interface paths on its compile lines), so
 * only inside this library the name "config-mbedtls.h" resolves here and
 * forwards to the vendor's own configuration.
 */
#ifndef GD32VW55X_MBEDTLS_REDIRECT_CONFIG_MBEDTLS_H_
#define GD32VW55X_MBEDTLS_REDIRECT_CONFIG_MBEDTLS_H_

#include "mbedtls/mbedtls_config.h"

#endif /* GD32VW55X_MBEDTLS_REDIRECT_CONFIG_MBEDTLS_H_ */
