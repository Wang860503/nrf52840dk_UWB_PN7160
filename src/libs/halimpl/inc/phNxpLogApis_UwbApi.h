/*
 *
 * Copyright 2020 NXP.
 *
 * NXP Confidential. This software is owned or controlled by NXP and may only be
 * used strictly in accordance with the applicable license terms. By expressly
 * accepting such terms or by downloading,installing, activating and/or
 * otherwise using the software, you are agreeing that you have read,and that
 * you agree to comply with and are bound by, such license terms. If you do not
 * agree to be bound by the applicable license terms, then you may not retain,
 * install, activate or otherwise use the software.
 *
 */

/* GENERATED FILE, DO NOT MODIFY! */

#ifndef _PHNXPLOG_UWBAPI_H
#define _PHNXPLOG_UWBAPI_H

#include <zephyr/logging/log.h>

#define PRINTK_LOG 0

#if PRINTK_LOG
#include <zephyr/sys/printk.h>
#endif

#define LOG_MODULE_NAME UWBAPI
#ifndef UWB_API_MAIN_FILE
LOG_MODULE_DECLARE(UWBAPI);
#endif

/* doc:start:uci-cmd-logging */
#ifndef ENABLE_UCI_CMD_LOGGING
#ifdef NDEBUG
/* If we are in release mode, no logging */
#define ENABLE_UCI_CMD_LOGGING DISABLED  // ENABLED | DISABLED
#else
#if (UWBIOT_LOG_SILENT == 1)
/* If we are in release mode, no logging */
#define ENABLE_UCI_CMD_LOGGING DISABLED  // ENABLED | DISABLED
#else
/* If we are in debug mode, enable logging.  But then, disable during
 * development */
#define ENABLE_UCI_CMD_LOGGING ENABLED  // ENABLED | DISABLED
#endif
#endif
#endif
/* doc:end:uci-cmd-logging */

#if (UWB_GLOBAL_LOG_LEVEL >= UWB_LOG_INFO_LEVEL) && \
    (UCICORE_LOG_LEVEL >= UWB_LOG_DEBUG_LEVEL)
#define ENABLE_UCI_MODULE_TRACES TRUE
#else
#define ENABLE_UCI_MODULE_TRACES FALSE
#endif

/* Check if we are double defining these macros */
#undef LOG_E
#undef LOG_W
#undef LOG_I
#undef LOG_D

#if defined(ENABLE_UCI_CMD_LOGGING) && (ENABLE_UCI_CMD_LOGGING == ENABLED)
/* * Zephyr Hexdump API 格式: LOG_HEXDUMP_INF(data_ptr, length, message_str)
 * 這會先印出 Message，然後換行印出美觀的 Hex Dump。
 */
#define LOG_TX(Message, Array, Size) LOG_HEXDUMP_INF(Array, Size, Message)
#define LOG_RX(Message, Array, Size) LOG_HEXDUMP_INF(Array, Size, Message)
#else
/* * 如果關閉 Log，定義為空操作 (do-while 0 是標準的 C 巨集安全寫法)
 * 原本的 SPINNER() 在 Zephyr 中通常不需要，除非那是用來餵 Watchdog 的。
 */
#define LOG_TX(Message, Array, Size) \
  do {                               \
  } while (0)
#define LOG_RX(Message, Array, Size) \
  do {                               \
  } while (0)
#endif

/*
 * Use the following macros.
 */
#if !PRINTK_LOG
#define LOG_E(...) LOG_ERR(__VA_ARGS__)
#define LOG_X8_E(VALUE) LOG_ERR("%s=0x%02X", #VALUE, VALUE)
#define LOG_U8_E(VALUE) LOG_ERR("%s=%u", #VALUE, VALUE)
#define LOG_X16_E(VALUE) LOG_ERR("%s=0x%04X", #VALUE, VALUE)
#define LOG_U16_E(VALUE) LOG_ERR("%s=%u", #VALUE, VALUE)
#define LOG_X32_E(VALUE) LOG_ERR("%s=0x%08X", #VALUE, VALUE)
#define LOG_U32_E(VALUE) LOG_ERR("%s=%u", #VALUE, VALUE)
#define LOG_AU8_E(ARRAY, LEN) LOG_HEXDUMP_ERR(ARRAY, LEN, #ARRAY)
#define LOG_MAU8_E(MESSAGE, ARRAY, LEN) LOG_HEXDUMP_ERR(ARRAY, LEN, MESSAGE)

#define LOG_W(...) LOG_WRN(__VA_ARGS__)
#define LOG_X8_W(VALUE) LOG_WRN("%s=0x%02X", #VALUE, VALUE)
#define LOG_U8_W(VALUE) LOG_WRN("%s=%u", #VALUE, VALUE)
#define LOG_X16_W(VALUE) LOG_WRN("%s=0x%04X", #VALUE, VALUE)
#define LOG_U16_W(VALUE) LOG_WRN("%s=%u", #VALUE, VALUE)
#define LOG_X32_W(VALUE) LOG_WRN("%s=0x%08X", #VALUE, VALUE)
#define LOG_U32_W(VALUE) LOG_WRN("%s=%u", #VALUE, VALUE)
#define LOG_AU8_W(ARRAY, LEN) LOG_HEXDUMP_WRN(ARRAY, LEN, #ARRAY)
#define LOG_MAU8_W(MESSAGE, ARRAY, LEN) LOG_HEXDUMP_WRN(ARRAY, LEN, MESSAGE)

#define LOG_I(...) LOG_INF(__VA_ARGS__)
#define LOG_X8_I(VALUE) LOG_INF("%s=0x%02X", #VALUE, VALUE)
#define LOG_U8_I(VALUE) LOG_INF("%s=%u", #VALUE, VALUE)
#define LOG_X16_I(VALUE) LOG_INF("%s=0x%04X", #VALUE, VALUE)
#define LOG_U16_I(VALUE) LOG_INF("%s=%u", #VALUE, VALUE)
#define LOG_X32_I(VALUE) LOG_INF("%s=0x%08X", #VALUE, VALUE)
#define LOG_U32_I(VALUE) LOG_INF("%s=%u", #VALUE, VALUE)
#define LOG_AU8_I(ARRAY, LEN) LOG_HEXDUMP_INF(ARRAY, LEN, #ARRAY)
#define LOG_MAU8_I(MESSAGE, ARRAY, LEN) LOG_HEXDUMP_INF(ARRAY, LEN, MESSAGE)

#define LOG_D(...) LOG_DBG(__VA_ARGS__)
#define LOG_X8_D(VALUE) LOG_DBG("%s=0x%02X", #VALUE, VALUE)
#define LOG_U8_D(VALUE) LOG_DBG("%s=%u", #VALUE, VALUE)
#define LOG_X16_D(VALUE) LOG_DBG("%s=0x%04X", #VALUE, VALUE)
#define LOG_U16_D(VALUE) LOG_DBG("%s=%u", #VALUE, VALUE)
#define LOG_X32_D(VALUE) LOG_DBG("%s=0x%08X", #VALUE, VALUE)
#define LOG_U32_D(VALUE) LOG_DBG("%s=%u", #VALUE, VALUE)
#define LOG_AU8_D(ARRAY, LEN) LOG_HEXDUMP_DBG(ARRAY, LEN, #ARRAY)
#define LOG_MAU8_D(MESSAGE, ARRAY, LEN) LOG_HEXDUMP_DBG(ARRAY, LEN, MESSAGE)

#else
/* Helper Macro: 用於 Hex Dump 的通用迴圈實作 */
/* ------------------------------------------------------------------------- */
#define PRINTK_HEXDUMP(PREFIX, MSG, PTR, LEN)           \
  do {                                                  \
    printk("%s%s (len=%d): ", PREFIX, MSG, (int)(LEN)); \
    const uint8_t* p = (const uint8_t*)(PTR);           \
    for (int i = 0; i < (LEN); i++) {                   \
      printk("%02X ", p[i]);                            \
    }                                                   \
    printk("\n");                                       \
  } while (0)

/* ------------------------------------------------------------------------- */
/* Error Level (E) */
/* ------------------------------------------------------------------------- */
#define LOG_E(fmt, ...)         \
  do {                          \
    printk("E: ");              \
    printk(fmt, ##__VA_ARGS__); \
    printk("\n");               \
  } while (0)
#define LOG_X8_E(VALUE) printk("E: %s=0x%02X\n", #VALUE, VALUE)
#define LOG_U8_E(VALUE) printk("E: %s=%u\n", #VALUE, VALUE)
#define LOG_X16_E(VALUE) printk("E: %s=0x%04X\n", #VALUE, VALUE)
#define LOG_U16_E(VALUE) printk("E: %s=%u\n", #VALUE, VALUE)
#define LOG_X32_E(VALUE) printk("E: %s=0x%08X\n", #VALUE, VALUE)
#define LOG_U32_E(VALUE) printk("E: %s=%u\n", #VALUE, VALUE)

/* Hex Dump Error */
#define LOG_AU8_E(ARRAY, LEN) PRINTK_HEXDUMP("E: ", #ARRAY, ARRAY, LEN)
#define LOG_MAU8_E(MESSAGE, ARRAY, LEN) \
  PRINTK_HEXDUMP("E: ", MESSAGE, ARRAY, LEN)

/* ------------------------------------------------------------------------- */
/* Warning Level (W) */
/* ------------------------------------------------------------------------- */
#define LOG_W(fmt, ...)         \
  do {                          \
    printk("W: ");              \
    printk(fmt, ##__VA_ARGS__); \
    printk("\n");               \
  } while (0)
#define LOG_X8_W(VALUE) printk("W: %s=0x%02X\n", #VALUE, VALUE)
#define LOG_U8_W(VALUE) printk("W: %s=%u\n", #VALUE, VALUE)
#define LOG_X16_W(VALUE) printk("W: %s=0x%04X\n", #VALUE, VALUE)
#define LOG_U16_W(VALUE) printk("W: %s=%u\n", #VALUE, VALUE)
#define LOG_X32_W(VALUE) printk("W: %s=0x%08X\n", #VALUE, VALUE)
#define LOG_U32_W(VALUE) printk("W: %s=%u\n", #VALUE, VALUE)

/* Hex Dump Warning */
#define LOG_AU8_W(ARRAY, LEN) PRINTK_HEXDUMP("W: ", #ARRAY, ARRAY, LEN)
#define LOG_MAU8_W(MESSAGE, ARRAY, LEN) \
  PRINTK_HEXDUMP("W: ", MESSAGE, ARRAY, LEN)

/* ------------------------------------------------------------------------- */
/* Info Level (I) */
/* ------------------------------------------------------------------------- */
#define LOG_I(fmt, ...)         \
  do {                          \
    printk("I: ");              \
    printk(fmt, ##__VA_ARGS__); \
    printk("\n");               \
  } while (0)
#define LOG_X8_I(VALUE) printk("I: %s=0x%02X\n", #VALUE, VALUE)
#define LOG_U8_I(VALUE) printk("I: %s=%u\n", #VALUE, VALUE)
#define LOG_X16_I(VALUE) printk("I: %s=0x%04X\n", #VALUE, VALUE)
#define LOG_U16_I(VALUE) printk("I: %s=%u\n", #VALUE, VALUE)
#define LOG_X32_I(VALUE) printk("I: %s=0x%08X\n", #VALUE, VALUE)
#define LOG_U32_I(VALUE) printk("I: %s=%u\n", #VALUE, VALUE)

/* Hex Dump Info */
#define LOG_AU8_I(ARRAY, LEN) PRINTK_HEXDUMP("I: ", #ARRAY, ARRAY, LEN)
#define LOG_MAU8_I(MESSAGE, ARRAY, LEN) \
  PRINTK_HEXDUMP("I: ", MESSAGE, ARRAY, LEN)

/* ------------------------------------------------------------------------- */
/* Debug Level (D) */
/* ------------------------------------------------------------------------- */
#define LOG_D(fmt, ...)         \
  do {                          \
    printk("D: ");              \
    printk(fmt, ##__VA_ARGS__); \
    printk("\n");               \
  } while (0)
#define LOG_X8_D(VALUE) printk("D: %s=0x%02X\n", #VALUE, VALUE)
#define LOG_U8_D(VALUE) printk("D: %s=%u\n", #VALUE, VALUE)
#define LOG_X16_D(VALUE) printk("D: %s=0x%04X\n", #VALUE, VALUE)
#define LOG_U16_D(VALUE) printk("D: %s=%u\n", #VALUE, VALUE)
#define LOG_X32_D(VALUE) printk("D: %s=0x%08X\n", #VALUE, VALUE)
#define LOG_U32_D(VALUE) printk("D: %s=%u\n", #VALUE, VALUE)

/* Hex Dump Debug */
#define LOG_AU8_D(ARRAY, LEN) PRINTK_HEXDUMP("D: ", #ARRAY, ARRAY, LEN)
#define LOG_MAU8_D(MESSAGE, ARRAY, LEN) \
  PRINTK_HEXDUMP("D: ", MESSAGE, ARRAY, LEN)
#endif
/*
 * These are the Legacy macros used for logging.
 * Do not use further.
 */
#define NXPLOG_UWBAPI_E LOG_E
#define NXPLOG_UWBAPI_W LOG_W
#define NXPLOG_UWBAPI_I LOG_I
#define NXPLOG_UWBAPI_D LOG_D

#define NXPLOG_APP_D LOG_D
#define NXPLOG_APP_I LOG_I
#define NXPLOG_APP_E LOG_E
#define NXPLOG_APP_W LOG_W

#define UCI_TRACE_E LOG_E
#define UCI_TRACE_W LOG_W
#define UCI_TRACE_I LOG_I
#define UCI_TRACE_D LOG_D

#define NXPLOG_UCIX_E LOG_E
#define NXPLOG_UCIX_W LOG_W
#define NXPLOG_UCIX_I LOG_I
#define NXPLOG_UCIX_D LOG_D

/*
 * These are the Legacy macros used for logging.
 * Do not use further.
 */
#define NXPLOG_UWB_TML_E LOG_E
#define NXPLOG_UWB_TML_W LOG_W
#define NXPLOG_UWB_TML_I LOG_I
#define NXPLOG_UWB_TML_D LOG_D

/*
 * These are the Legacy macros used for logging.
 * Do not use further.
 */
#define NXPLOG_UCIX_E LOG_E
#define NXPLOG_UCIX_W LOG_W
#define NXPLOG_UCIX_I LOG_I
#define NXPLOG_UCIX_D LOG_D

/*
 * These are the Legacy macros used for logging.
 * Do not use further.
 */
#define NXPLOG_UCIHAL_E LOG_E
#define NXPLOG_UCIHAL_W LOG_W
#define NXPLOG_UCIHAL_I LOG_I
#define NXPLOG_UCIHAL_D LOG_D

/*
 * These are the Legacy macros used for logging.
 * Do not use further.
 */
#define NXPLOG_UWB_FWDNLD_E LOG_E
#define NXPLOG_UWB_FWDNLD_W LOG_W
#define NXPLOG_UWB_FWDNLD_I LOG_I
#define NXPLOG_UWB_FWDNLD_D LOG_D

/*
 * These are the Legacy macros used for logging.
 * Do not use further.
 */
#define UCI_TRACE_E LOG_E
#define UCI_TRACE_W LOG_W
#define UCI_TRACE_I LOG_I
#define UCI_TRACE_D LOG_D
#endif /* _PHNXPLOG_UWBAPI_H */
