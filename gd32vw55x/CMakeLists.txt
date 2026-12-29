# SPDX-License-Identifier: Apache-2.0
#
# GD32VW55x "true HAL" + WiFi stack, combined into a single module library
# (hal_gigadevice). The HAL part -- device/system init plus the GD32 standard
# peripheral library -- is always built. The WiFi stack (vendor macsw /
# wifi_manager control plane, plf platform glue, mbedtls subset and the
# prebuilt MAC/PHY/supplicant blobs) is added only when the gd32 WiFi driver
# (CONFIG_WIFI_GD32) is enabled.
#
# Layout: the vendor tree lives in MSDK/ (including MSDK/lib/ with the prebuilt
# archives and MSDK/plf/GD32VW55x_standard_peripheral/ with the GD32 standard
# peripheral library); config/ (platform_def.h) and ROM-EXPORT/ sit at the module root.

zephyr_library_named(hal_gigadevice)

set(GD32VW55X_HAL_DIR  ${CMAKE_CURRENT_LIST_DIR})
set(GD32VW55X_MSDK_DIR ${GD32VW55X_HAL_DIR}/MSDK)
set(GD32VW55X_STD_DIR  ${GD32VW55X_MSDK_DIR}/plf/GD32VW55x_standard_peripheral)

# SoC-macro (GD32VW553H) referenced by the vendor device/peripheral headers.
string(TOUPPER ${CONFIG_SOC} gd32_soc_uc)
zephyr_compile_definitions(${gd32_soc_uc})

# As in the GD SDK build: without CFG_RTOS, ll.h's GLOBAL_INT_DISABLE/RESTORE
# enable interrupts instead of masking them (sys_enter/exit_critical in the soc shim).
zephyr_library_compile_definitions(CFG_RTOS)

# The standard peripheral headers reference HXTAL_VALUE; define it globally
# (mirrors upstream hal_gigadevice). gd32vw55x defaults to
# GD32_HXTAL_FIRMWARE_DEFINED, in which case neither branch fires.
if(CONFIG_GD32_HXTAL_8MHZ)
  zephyr_compile_definitions(HXTAL_VALUE=8000000 HXTAL_VALUE_25M=8000000)
elseif(CONFIG_GD32_HXTAL_25MHZ)
  zephyr_compile_definitions(HXTAL_VALUE=25000000 HXTAL_VALUE_8M=25000000)
endif()

if(CONFIG_GD32_HAS_IRC_32K)
  zephyr_compile_definitions(IRC32K_VALUE=${CONFIG_GD32_LOW_SPEED_IRC_FREQUENCY})
endif()

if(CONFIG_GD32_HAS_IRC_40K)
  zephyr_compile_definitions(IRC40K_VALUE=${CONFIG_GD32_LOW_SPEED_IRC_FREQUENCY})
endif()

# include/ MUST stay first: its gd32vw55x.h wraps the vendor device header via
# #include_next (it defines BITS/GET_BITS before the vendor header needs them,
# and shields Zephyr's CONFIG_BOARD from platform_def.h).
zephyr_include_directories(
  ${GD32VW55X_HAL_DIR}/include
  # Real gd32vw55x.h (the #include_next target) + system_gd32vw55x.c live here.
  ${GD32VW55X_MSDK_DIR}/plf/riscv/gd32vw55x
  ${GD32VW55X_STD_DIR}
  ${GD32VW55X_STD_DIR}/Include
  ${GD32VW55X_MSDK_DIR}/plf/riscv/NMSIS/Core/Include
  # platform_def.h lives here.
  ${GD32VW55X_HAL_DIR}/config
)

# app_cfg.h is only needed by system_gd32vw55x.c; keep MSDK/app off the global path.
zephyr_library_include_directories(${GD32VW55X_MSDK_DIR}/app)

# SoC system init (SystemInit / system clock setup).
zephyr_library_sources(${GD32VW55X_MSDK_DIR}/plf/riscv/gd32vw55x/system_gd32vw55x.c)

# GD32 standard peripheral library. Only the peripherals a Zephyr driver
# enabled via USE_GD32_* are compiled here (for gd32vw55x today:
# DBG/GPIO/RCU/USART). The WiFi-only peripherals (CAU/HAU/PKCAU/FMC/TRNG/PMU/
# ECLIC/EXTI/RTC) are built in the CONFIG_WIFI_GD32 section below instead,
# since nothing else uses them.
set(GD32VW55X_STD_SRC ${GD32VW55X_STD_DIR}/Source)
zephyr_library_sources_ifdef(CONFIG_USE_GD32_ADC      ${GD32VW55X_STD_SRC}/gd32vw55x_adc.c)
zephyr_library_sources_ifdef(CONFIG_USE_GD32_BKP      ${GD32VW55X_STD_SRC}/gd32vw55x_bkp.c)
zephyr_library_sources_ifdef(CONFIG_USE_GD32_CAN      ${GD32VW55X_STD_SRC}/gd32vw55x_can.c)
zephyr_library_sources_ifdef(CONFIG_USE_GD32_CMP      ${GD32VW55X_STD_SRC}/gd32vw55x_cmp.c)
zephyr_library_sources_ifdef(CONFIG_USE_GD32_CEC      ${GD32VW55X_STD_SRC}/gd32vw55x_cec.c)
zephyr_library_sources_ifdef(CONFIG_USE_GD32_CRC      ${GD32VW55X_STD_SRC}/gd32vw55x_crc.c)
zephyr_library_sources_ifdef(CONFIG_USE_GD32_CTC      ${GD32VW55X_STD_SRC}/gd32vw55x_ctc.c)
zephyr_library_sources_ifdef(CONFIG_USE_GD32_DAC      ${GD32VW55X_STD_SRC}/gd32vw55x_dac.c)
zephyr_library_sources_ifdef(CONFIG_USE_GD32_DBG      ${GD32VW55X_STD_SRC}/gd32vw55x_dbg.c)
zephyr_library_sources_ifdef(CONFIG_USE_GD32_DCI      ${GD32VW55X_STD_SRC}/gd32vw55x_dci.c)
zephyr_library_sources_ifdef(CONFIG_USE_GD32_DMA      ${GD32VW55X_STD_SRC}/gd32vw55x_dma.c)
zephyr_library_sources_ifdef(CONFIG_USE_GD32_EXMC     ${GD32VW55X_STD_SRC}/gd32vw55x_exmc.c)
zephyr_library_sources_ifdef(CONFIG_USE_GD32_EXTI     ${GD32VW55X_STD_SRC}/gd32vw55x_exti.c)
zephyr_library_sources_ifdef(CONFIG_USE_GD32_FMC      ${GD32VW55X_STD_SRC}/gd32vw55x_fmc.c)
zephyr_library_sources_ifdef(CONFIG_USE_GD32_FWDGT    ${GD32VW55X_STD_SRC}/gd32vw55x_fwdgt.c)
zephyr_library_sources_ifdef(CONFIG_USE_GD32_GPIO     ${GD32VW55X_STD_SRC}/gd32vw55x_gpio.c)
zephyr_library_sources_ifdef(CONFIG_USE_GD32_I2C      ${GD32VW55X_STD_SRC}/gd32vw55x_i2c.c)
zephyr_library_sources_ifdef(CONFIG_USE_GD32_IREF     ${GD32VW55X_STD_SRC}/gd32vw55x_iref.c)
zephyr_library_sources_ifdef(CONFIG_USE_GD32_MISC     ${GD32VW55X_STD_SRC}/gd32vw55x_misc.c)
zephyr_library_sources_ifdef(CONFIG_USE_GD32_PMU      ${GD32VW55X_STD_SRC}/gd32vw55x_pmu.c)
zephyr_library_sources_ifdef(CONFIG_USE_GD32_RCU      ${GD32VW55X_STD_SRC}/gd32vw55x_rcu.c)
zephyr_library_sources_ifdef(CONFIG_USE_GD32_RTC      ${GD32VW55X_STD_SRC}/gd32vw55x_rtc.c)
zephyr_library_sources_ifdef(CONFIG_USE_GD32_SDIO     ${GD32VW55X_STD_SRC}/gd32vw55x_sdio.c)
zephyr_library_sources_ifdef(CONFIG_USE_GD32_SPI      ${GD32VW55X_STD_SRC}/gd32vw55x_spi.c)
zephyr_library_sources_ifdef(CONFIG_USE_GD32_SYSCFG   ${GD32VW55X_STD_SRC}/gd32vw55x_syscfg.c)
zephyr_library_sources_ifdef(CONFIG_USE_GD32_TIMER    ${GD32VW55X_STD_SRC}/gd32vw55x_timer.c)
zephyr_library_sources_ifdef(CONFIG_USE_GD32_TRNG     ${GD32VW55X_STD_SRC}/gd32vw55x_trng.c)
zephyr_library_sources_ifdef(CONFIG_USE_GD32_USART    ${GD32VW55X_STD_SRC}/gd32vw55x_usart.c)
zephyr_library_sources_ifdef(CONFIG_USE_GD32_WWDGT    ${GD32VW55X_STD_SRC}/gd32vw55x_wwdgt.c)

# Raw-flash API (program/erase through the mask-ROM routines): used by the
# Zephyr flash driver and by the WiFi stack (nvds).
if(CONFIG_SOC_FLASH_GD32VW55X OR CONFIG_WIFI_GD32)
  zephyr_include_directories(${GD32VW55X_MSDK_DIR}/plf/src/raw_flash)
  zephyr_library_include_directories(
    ${GD32VW55X_HAL_DIR}/ROM-EXPORT/bootloader
    ${GD32VW55X_HAL_DIR}/ROM-EXPORT/halcomm
    ${GD32VW55X_MSDK_DIR}/rtos/rtos_wrapper
    ${GD32VW55X_MSDK_DIR}/plf/riscv/arch/ll
    # compiler.h, included by util/include/slist.h.
    ${GD32VW55X_MSDK_DIR}/plf/riscv/arch/compiler
    ${GD32VW55X_MSDK_DIR}/util/include
  )
  zephyr_library_sources(
    ${GD32VW55X_MSDK_DIR}/plf/src/raw_flash/raw_flash_api.c
    ${GD32VW55X_MSDK_DIR}/util/src/slist.c
    ${GD32VW55X_STD_SRC}/gd32vw55x_fmc.c
    ${GD32VW55X_HAL_DIR}/port/rom_api.c
  )
endif()

# ===========================================================================
# WiFi stack: the vendor macsw/wifi_manager control plane, the platform (plf)
# glue it depends on, the mbedtls subset used by the WPA handshake, and the
# prebuilt MAC/PHY/supplicant blobs. Only built when CONFIG_WIFI_GD32.
# ===========================================================================
if(CONFIG_WIFI_GD32)

# The vendor lwIP port (lwip/arch.h) includes <unistd.h> to obtain ssize_t. On
# Zephyr that resolves to include/zephyr/posix/unistd.h, which transitively
# pulls in net/socket.h -> net_if.h, colliding with the vendor `void *`
# net_if_up()/net_if_down()/net_l2_send() prototypes used by the control-plane
# sources. LWIP_NO_UNISTD_H makes lwip fall back to its own ssize_t typedef and
# skip <unistd.h>. PLATFORM_OS_ZEPHYR selects the Zephyr flavour of the rtos
# wrapper priority mapping. Both are needed by the driver glue too, so they are
# set globally.
zephyr_compile_definitions(LWIP_NO_UNISTD_H=1 PLATFORM_OS_ZEPHYR)

# Vendor NAN USD switch (commented out in macsw/export/wlan_config.h) driven
# from Kconfig so it can be enabled per build via conf fragments.
zephyr_compile_definitions_ifdef(CONFIG_WIFI_GD32_NAN_USD CFG_NAN_USD)

zephyr_include_directories(
  ${GD32VW55X_MSDK_DIR}/macsw/export
  ${GD32VW55X_MSDK_DIR}/wifi_manager
  ${GD32VW55X_MSDK_DIR}/wifi_manager/wpas
  ${GD32VW55X_MSDK_DIR}/rtos/rtos_wrapper
  # app_cfg.h lives here; wifi_manager headers (wifi_vif.h, wifi_net_ip.h, ...)
  # include it for platform/board configuration.
  ${GD32VW55X_MSDK_DIR}/app
  # wifi_netif.h lives here; included by wifi_vif.h / wifi_net_ip.h.
  ${GD32VW55X_MSDK_DIR}/lwip/lwip/port
  # compiler.h (macsw's compiler abstraction); pulled in by macsw/export/co_math.h
  # and lwip/lwip/port/arch/cc.h.
  ${GD32VW55X_MSDK_DIR}/plf/riscv/arch/compiler
  # ll.h (linked-list helpers) for wifi_manager/wpas/wpas_includes.h.
  ${GD32VW55X_MSDK_DIR}/plf/riscv/arch/ll
  # arch.h for the platform layer (gd32vw55x_platform.c) -- NOT lwip/arch.h.
  ${GD32VW55X_MSDK_DIR}/plf/riscv/arch
  # boot.h, included by plf/riscv/arch/arch.h.
  ${GD32VW55X_MSDK_DIR}/plf/riscv/arch/boot
  # systime.h for wifi_manager/wpas/wpas_comm.h.
  ${GD32VW55X_MSDK_DIR}/plf/src/time
  # gd32vw55x_platform.h (wifi_init.c) and other platform sources.
  ${GD32VW55X_MSDK_DIR}/plf/src
  # nvds_flash.h (wifi_netlink.c).
  ${GD32VW55X_MSDK_DIR}/plf/src/nvds
  # raw_flash_api.h (raw_flash_init).
  ${GD32VW55X_MSDK_DIR}/plf/src/raw_flash
  # Platform sub-peripheral headers for gd32vw55x_platform.c.
  ${GD32VW55X_MSDK_DIR}/plf/src/uart
  ${GD32VW55X_MSDK_DIR}/plf/src/rf
  ${GD32VW55X_MSDK_DIR}/plf/src/dma
  ${GD32VW55X_MSDK_DIR}/plf/src/trng
  # ROM export headers: rom_export.h / rom_api.h (rom_flash_* -> p_rom_api).
  ${GD32VW55X_HAL_DIR}/ROM-EXPORT/bootloader
  ${GD32VW55X_HAL_DIR}/ROM-EXPORT/halcomm
  # util: dlist.h / util.h / dbg_print.h / user_setting.h.
  ${GD32VW55X_MSDK_DIR}/util/include
  # GD32VW55x standard peripheral library headers (cau/hau/fmc/trng ...).
  ${GD32VW55X_STD_DIR}/Include
  # NMSIS (Nuclei CMSIS) DSP headers: riscv_math.h for plf/src/dsp.c.
  ${GD32VW55X_MSDK_DIR}/plf/riscv/NMSIS/DSP/Include
  # lwIP headers only (pbuf.h/ip4_addr.h/...); the vendor's own lwIP .c files are
  # intentionally NOT compiled -- the data path is bridged to Zephyr instead.
  ${GD32VW55X_MSDK_DIR}/lwip/lwip/src/include
)

# Control plane (source available, RTOS-agnostic aside from the sys_*/lwip_*
# calls implemented by the Zephyr glue).
zephyr_library_sources(
  ${GD32VW55X_MSDK_DIR}/wifi_manager/wifi_eloop.c
  ${GD32VW55X_MSDK_DIR}/wifi_manager/wifi_init.c
  ${GD32VW55X_MSDK_DIR}/wifi_manager/wifi_management.c
  ${GD32VW55X_MSDK_DIR}/wifi_manager/wifi_nan_usd.c
  ${GD32VW55X_MSDK_DIR}/wifi_manager/wifi_net_ip.c
  ${GD32VW55X_MSDK_DIR}/wifi_manager/wifi_netlink.c
  ${GD32VW55X_MSDK_DIR}/wifi_manager/wifi_vif.c
  ${GD32VW55X_MSDK_DIR}/wifi_manager/wifi_wpa.c
)

# Platform layer sources (power/irq/time/calibration storage) required by
# libwifi.a/librf.a at *link* time (rf_power_on, wifi_power_on, systick_udelay,
# nvds_*, raw_flash_*, cfft_f32, ...).
zephyr_library_sources(
  ${GD32VW55X_MSDK_DIR}/plf/src/gd32vw55x_platform.c
  ${GD32VW55X_MSDK_DIR}/plf/src/time/systime.c
  ${GD32VW55X_MSDK_DIR}/plf/src/dsp.c
  ${GD32VW55X_MSDK_DIR}/plf/src/nvds/nvds_flash.c
  # init_rom.c defines p_rom_api (the ROM function table used via the
  # rom_flash_read/write/erase macros in raw_flash_api.c / nvds_flash.c).
  ${GD32VW55X_MSDK_DIR}/plf/src/init_rom.c
  # wakelock.c: sys_wakelock_acquire/release (referenced by librf.a LPDS code).
  ${GD32VW55X_MSDK_DIR}/plf/src/wakelock.c
  ${GD32VW55X_MSDK_DIR}/util/src/user_setting.c
  # dlist.c / crc.c: list helpers + crc32 (nvds_flash.c checksum).
  ${GD32VW55X_MSDK_DIR}/util/src/dlist.c
  ${GD32VW55X_MSDK_DIR}/util/src/crc.c
)

# GD32VW55x standard peripheral sources used by the platform layer and by the
# mbedtls hardware-alt modules (CAU = AES/DES engine, HAU = hash engine,
# PKCAU = public-key engine, TRNG = hardware random,
# PMU = WiFi power control, ECLIC = interrupt ctl, EXTI/RTC = wakeup helpers).
# These have no Zephyr driver enabling them via USE_GD32_*, so they are built
# here rather than via the USE_GD32_* section above. FMC comes with the
# raw-flash API above.
zephyr_library_sources(
  ${GD32VW55X_STD_SRC}/gd32vw55x_cau.c
  ${GD32VW55X_STD_SRC}/gd32vw55x_cau_aes.c
  ${GD32VW55X_STD_SRC}/gd32vw55x_hau.c
  ${GD32VW55X_STD_SRC}/gd32vw55x_hau_sha_md5.c
  ${GD32VW55X_STD_SRC}/gd32vw55x_pkcau.c
  ${GD32VW55X_STD_SRC}/gd32vw55x_trng.c
  ${GD32VW55X_STD_SRC}/gd32vw55x_pmu.c
  ${GD32VW55X_STD_SRC}/gd32vw55x_eclic.c
  ${GD32VW55X_STD_SRC}/gd32vw55x_exti.c
  ${GD32VW55X_STD_SRC}/gd32vw55x_rtc.c
  # Platform trng wrapper (distinct from gd32vw55x_trng.c).
  ${GD32VW55X_MSDK_DIR}/plf/src/trng/trng.c
)

# mbedtls subset for the WPA SAE/4-way-handshake crypto that libwpas.a needs
# (bignum/ecp/ecdh/pk) plus the GD32 hardware-alt modules wired to CAU/HAU.
#
# Kept private to this library so it can coexist with Zephyr's own mbedtls
# module: the headers are not exported, and gd_mbedtls_rename.h (forced into
# every source here) renames all vendor mbedtls_* symbols to gd_mbedtls_*.
# Only init_rom.c, nvds_flash.c and wifi_wpa.c use it outside library/.
zephyr_library_include_directories(${GD32VW55X_MSDK_DIR}/mbedtls/mbedtls/include)
# The mbedTLS interface library also leaks MBEDTLS_CONFIG_FILE="config-mbedtls.h"
# into this library's compile lines; redirect that name to the vendor's own
# config (mbedtls_redirect/ sits on this library's private include path).
zephyr_library_include_directories(${GD32VW55X_HAL_DIR}/mbedtls_redirect)
zephyr_library_compile_options("SHELL:-include ${GD32VW55X_MSDK_DIR}/mbedtls/gd_mbedtls_rename.h")
# Zephyr's mbedtls module exports its config-file macros to every library; drop
# them here so the vendor copy keeps its own mbedtls/mbedtls_config.h.
zephyr_library_compile_options(-UMBEDTLS_CONFIG_FILE -UTF_PSA_CRYPTO_CONFIG_FILE)
set(GD32_MBEDTLS_LIB_DIR ${GD32VW55X_MSDK_DIR}/mbedtls/mbedtls/library)
zephyr_library_sources(
  ${GD32_MBEDTLS_LIB_DIR}/bignum.c
  ${GD32_MBEDTLS_LIB_DIR}/bignum_core.c
  ${GD32_MBEDTLS_LIB_DIR}/ecp.c
  ${GD32_MBEDTLS_LIB_DIR}/ecp_curves.c
  ${GD32_MBEDTLS_LIB_DIR}/ecdh.c
  ${GD32_MBEDTLS_LIB_DIR}/ecdsa.c
  ${GD32_MBEDTLS_LIB_DIR}/rsa.c
  # rsa_alt_helpers.c: GD32 PKCAU glue + mbedtls_hwpka_flag users.
  ${GD32_MBEDTLS_LIB_DIR}/rsa_alt_helpers.c
  ${GD32_MBEDTLS_LIB_DIR}/pk.c
  ${GD32_MBEDTLS_LIB_DIR}/pk_wrap.c
  # platform.c: mbedtls_calloc/mbedtls_free + mbedtls_hwpka_flag definition.
  ${GD32_MBEDTLS_LIB_DIR}/platform.c
  ${GD32_MBEDTLS_LIB_DIR}/asn1write.c
  ${GD32_MBEDTLS_LIB_DIR}/asn1parse.c
  ${GD32_MBEDTLS_LIB_DIR}/oid.c
  ${GD32_MBEDTLS_LIB_DIR}/platform_util.c
  ${GD32_MBEDTLS_LIB_DIR}/constant_time.c
  ${GD32_MBEDTLS_LIB_DIR}/aes.c
  ${GD32_MBEDTLS_LIB_DIR}/aes_alt.c
  ${GD32_MBEDTLS_LIB_DIR}/md5.c
  ${GD32_MBEDTLS_LIB_DIR}/sha1.c
  ${GD32_MBEDTLS_LIB_DIR}/sha256.c
  ${GD32_MBEDTLS_LIB_DIR}/sha256_alt.c
  # md.c (mbedtls_md_*, used by rsa.c padding) and hmac_drbg.c (bignum
  # random-point blinding in ecp.c). sha3.c/sha512.c are pulled in because md.c
  # registers every hash enabled in mbedtls_config.h.
  ${GD32_MBEDTLS_LIB_DIR}/md.c
  ${GD32_MBEDTLS_LIB_DIR}/hmac_drbg.c
  ${GD32_MBEDTLS_LIB_DIR}/sha3.c
  ${GD32_MBEDTLS_LIB_DIR}/sha512.c
)

# BLE controller (drivers/bluetooth/hci/hci_gd32.c). libble_*.a must precede
# librf.a on the link line: it pulls the BLE RF calibration from there.
set(GD32VW55X_BLE_LIBS)
if(CONFIG_BT_GD32)
  zephyr_include_directories(${GD32VW55X_MSDK_DIR}/blesw/src/export)
  zephyr_library_sources(
    # aes_ecb_encrypt_128 (on top of mbedtls aes.c above).
    ${GD32VW55X_MSDK_DIR}/util/src/aes_ecb.c
    # trace_btsnoop* (empty stubs while CFG_GD_TRACE_EXT is off).
    ${GD32VW55X_MSDK_DIR}/util/src/trace_ext.c
  )
  if(CONFIG_BT_GD32_LIB_MIN)
    set(GD32VW55X_BLE_LIBS ${GD32VW55X_MSDK_DIR}/lib/libble_min.a)
  else()
    set(GD32VW55X_BLE_LIBS ${GD32VW55X_MSDK_DIR}/lib/libble_max.a)
  endif()
endif()

# Prebuilt MAC/PHY + wpa_supplicant blobs and the NMSIS DSP library matching
# -march=rv32imafcbp (cfft_f32 for plf/src/dsp.c).
#
# --wrap: libwifi.a expects `net_if_up`/`net_if_down` (void *) but Zephyr's own
# subsys/net/ip/net_if.c defines symbols with those exact names
# (struct net_if *). Redirect only the blob's references to the glue shims
# (__wrap_net_if_up/__wrap_net_if_down in drivers/wifi/gd32) and let every other
# caller keep resolving to the real Zephyr function via __real_net_if_*.
# --wrap=wifi_sleep disables the WiFi LPDS (deep-sleep) entry for bring-up.
# --wrap=dbg_assert_err routes the vendor assert to a recoverable handler.
zephyr_link_libraries(
  ${GD32VW55X_BLE_LIBS}
  ${GD32VW55X_MSDK_DIR}/lib/libwifi.a
  ${GD32VW55X_MSDK_DIR}/lib/libwpas.a
  ${GD32VW55X_MSDK_DIR}/lib/librf.a
  ${GD32VW55X_MSDK_DIR}/lib/libnmsis_dsp_rv32imafcbp.a
  -Wl,--wrap=net_if_up
  -Wl,--wrap=net_if_down
  -Wl,--wrap=net_if_set_default
  -Wl,--wrap=dbg_assert_err
  -Wl,--wrap=wifi_sleep
)

endif() # CONFIG_WIFI_GD32
