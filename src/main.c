/*
 * Copyright (c) 2018 Nordic Semiconductor ASA
 *
 * SPDX-License-Identifier: LicenseRef-Nordic-5-Clause
 */

/** @file
 *  @brief Nordic UART Bridge Service (NUS) sample
 */
#include <bluetooth/services/nus.h>
#include <dk_buttons_and_leds.h>
#include <soc.h>
#include <stdio.h>
#include <string.h>
#include <uart_async_adapter.h>
#include <zephyr/bluetooth/bluetooth.h>
#include <zephyr/bluetooth/gatt.h>
#include <zephyr/bluetooth/hci.h>
#include <zephyr/bluetooth/uuid.h>
#include <zephyr/device.h>
#include <zephyr/devicetree.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/drivers/uart.h>
#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>
#include <zephyr/settings/settings.h>
#include <zephyr/types.h>
#include <zephyr/usb/usb_device.h>

#include "UWBT_BuildConfig.h"
#include "nfc_task.h"
#include "nxp_logic/inc/TLV_Types_i.h"
#include "phOsalUwb.h"
#include "phUwbStatus.h"
#include "private_profile_interface.h"
#include "pwm.h"

#define LOG_MODULE_NAME peripheral_uart
LOG_MODULE_REGISTER(LOG_MODULE_NAME);

/*! Number of maximum connections supported at application level. Do not modify
   this directly. Redefine it in app_preinclude.h if the application supports
   multiple connections */
#ifndef gAppMaxConnections_c
#define gAppMaxConnections_c (1U)
#endif

#define STACKSIZE CONFIG_BT_NUS_THREAD_STACK_SIZE
#define PRIORITY 7

#define DEVICE_NAME CONFIG_BT_DEVICE_NAME
#define DEVICE_NAME_LEN (sizeof(DEVICE_NAME) - 1)

#define RUN_STATUS_LED DK_LED1
#define RUN_LED_BLINK_INTERVAL 1000

#define CON_STATUS_LED DK_LED2

#define KEY_PASSKEY_ACCEPT DK_BTN1_MSK
#define KEY_PASSKEY_REJECT DK_BTN2_MSK

#define UART_BUF_SIZE CONFIG_BT_NUS_UART_BUFFER_SIZE
#define UART_WAIT_FOR_BUF_DELAY K_MSEC(50)
#define UART_WAIT_FOR_RX CONFIG_BT_NUS_UART_RX_WAIT_TIME
#define BLE_CONN_CB_MAX_REENTRANCE_TIMEOUT (0x2000)

extern void UWBDemo_Init(void);
extern bool handleSingleStopSession(uint8_t deviceId);

static K_SEM_DEFINE(stop_uwb_sem, 0, 1);
#define STOP_THREAD_STACK_SIZE 1024
#define STOP_THREAD_PRIORITY 0
void stop_uwb_thread_entry(void* p1, void* p2, void* p3);

K_THREAD_DEFINE(stop_uwb_tid, STOP_THREAD_STACK_SIZE, stop_uwb_thread_entry,
                NULL, NULL, NULL, STOP_THREAD_PRIORITY, 0, 0);

// NFC Thread
/*
#define NFC_THREAD_STACK_SIZE 2048
#define NFC_THREAD_PRIORITY 5
void nfc_thread_entry(void* p1, void* p2, void* p3);
K_THREAD_DEFINE(nfc_tid, NFC_THREAD_STACK_SIZE, nfc_thread_entry, NULL, NULL,
                NULL, NFC_THREAD_PRIORITY, 0, 0);
*/
typedef struct appPeerInfo_tag {
  uint8_t deviceId;
  uint8_t ntf_cfg;
} appPeerInfo_t;

#define LED0_NODE DT_ALIAS(led0)
static const struct gpio_dt_spec status_led =
    GPIO_DT_SPEC_GET(LED0_NODE, gpios);

static K_SEM_DEFINE(ble_init_ok, 0, 1);

struct bt_conn* current_conn;
static struct bt_conn* auth_conn;
static struct k_work adv_work;

static const struct device* uart = DEVICE_DT_GET(DT_CHOSEN(nordic_nus_uart));
static struct k_work_delayable uart_work;

struct uart_data_t {
  void* fifo_reserved;
  uint8_t data[UART_BUF_SIZE];
  uint16_t len;
};

static K_FIFO_DEFINE(fifo_uart_tx_data);
static K_FIFO_DEFINE(fifo_uart_rx_data);

void heartbeat_thread_entry(void* p1, void* p2, void* p3);
K_THREAD_DEFINE(heartbeat_tid, 512, heartbeat_thread_entry, NULL, NULL, NULL, 5,
                0, 0);

static appPeerInfo_t mPeerInformation[gAppMaxConnections_c];

static const struct bt_data ad[] = {
    BT_DATA_BYTES(BT_DATA_FLAGS, (BT_LE_AD_GENERAL | BT_LE_AD_NO_BREDR)),
    BT_DATA(BT_DATA_NAME_COMPLETE, DEVICE_NAME, DEVICE_NAME_LEN),
};

static const struct bt_data sd[] = {
    BT_DATA_BYTES(BT_DATA_UUID128_ALL, BT_UUID_NUS_VAL),
};

extern void* mTlvMutex;

enum {
  QPPS_VALUE_NTF_OFF = 0x00,
  QPPS_VALUE_NTF_ON = 0x01,
};

#define gInvalidDeviceId_c (0xFFU)
#define gInvalidNvmIndex_c (0xFFU)

#ifdef CONFIG_UART_ASYNC_ADAPTER
UART_ASYNC_ADAPTER_INST_DEFINE(async_adapter);
#else
#define async_adapter NULL
#endif

unsigned short volatile nfc_mode = 0;
unsigned short volatile pn7150_detected = 0;

// void nfc_thread_entry(void* p1, void* p2, void* p3) { task_nfc(); }

void stop_uwb_thread_entry(void* p1, void* p2, void* p3) {
  while (1) {
    k_sem_take(&stop_uwb_sem, K_FOREVER);

    printk(
        "StopThread: High Priority Stop Sequence Started (Data Blocked)...\n");

    if (phOsalUwb_LockMutex(mTlvMutex) != UWBSTATUS_SUCCESS) {
      printk("BleApp_ConnectionCallback timeout");
    }

    /* 1. 嘗試停止 Session (原本的邏輯) */
    if (!handleSingleStopSession((uint8_t)0)) {
      printk("Stopping session failed\n");
    }

    /* 4. 關閉 UWB 電源 (可選) */
    if (current_conn == 0) {
#if defined(cPWR_UsePowerDownMode) && (cPWR_UsePowerDownMode)
      UWBT_PowerModeEnter(UWBT_POWER_DOWN_MODE);
      PWR_AllowDeviceToSleep();
#endif
    }
    (void)phOsalUwb_UnlockMutex(mTlvMutex);
    printk("StopThread: Cleanup Done. Waiting for buffer release...\n");
  }
}

void heartbeat_thread_entry(void* p1, void* p2, void* p3) {
  /* 檢查 GPIO 裝置是否就緒 */
  if (!gpio_is_ready_dt(&status_led)) {
    printk("Error: Heartbeat LED device not ready\n");
    return;
  }

  /* 設定為輸出模式 */
  int ret = gpio_pin_configure_dt(&status_led, GPIO_OUTPUT_ACTIVE);
  if (ret < 0) {
    printk("Error: Failed to configure Heartbeat LED\n");
    return;
  }

  /* 3. 無窮迴圈閃爍 */
  while (1) {
    gpio_pin_toggle_dt(&status_led);

    /* 每 1000ms (1秒) 閃一次 */
    /* 這會釋放 CPU 資源給其他 Thread (例如 UWB Reader) */
    k_msleep(1000);
  }
}

static void uart_work_handler(struct k_work* item) {
  struct uart_data_t* buf;

  buf = k_malloc(sizeof(*buf));
  if (buf) {
    buf->len = 0;
  } else {
    LOG_WRN("Not able to allocate UART receive buffer");
    k_work_reschedule(&uart_work, UART_WAIT_FOR_BUF_DELAY);
    return;
  }

  uart_rx_enable(uart, buf->data, sizeof(buf->data), UART_WAIT_FOR_RX);
}

static void adv_work_handler(struct k_work* work) {
  int err = bt_le_adv_start(BT_LE_ADV_CONN_FAST_2, ad, ARRAY_SIZE(ad), sd,
                            ARRAY_SIZE(sd));

  if (err) {
    printk("Advertising failed to start (err %d)", err);
    return;
  }

  printk("Advertising successfully started\n");
}

void device_init_handler() {
  int conn_id = 0;
  mPeerInformation[0].deviceId = conn_id;

  printk("%s start\n", __FUNCTION__);

  if (phOsalUwb_LockMutex(mTlvMutex) != UWBSTATUS_SUCCESS) {
    printk("BleApp_ConnectionCallback timeout");
  }

  if (!handleDeviceInit()) {
    printk("Device init failed\n");
  }

  (void)phOsalUwb_UnlockMutex(mTlvMutex);

  /* Subscribe client*/
  (void)Qpp_Subscribe(conn_id);

#if TAG_BUILD_CFG == MANUF_TEST_BUILD || TAG_BUILD_CFG == VALIDATION_V3_BUILD
  bleConnection = TRUE;
#endif
}

void advertising_start(void) { k_work_submit(&adv_work); }

static void connected(struct bt_conn* conn, uint8_t err) {
  char addr[BT_ADDR_LE_STR_LEN];

  if (err) {
    LOG_ERR("Connection failed, err 0x%02x %s", err, bt_hci_err_to_str(err));
    return;
  }

  bt_addr_le_to_str(bt_conn_get_dst(conn), addr, sizeof(addr));
  printk("Connected %s\n", addr);

  uint8_t conn_id = bt_conn_index(conn);
  printk("Assigned Device ID: %d\n", conn_id);

  current_conn = bt_conn_ref(conn);

#ifdef CONFIG_DK_LIBRARY
  dk_set_led_on(CON_STATUS_LED);
#endif
}

static void disconnected(struct bt_conn* conn, uint8_t reason) {
  char addr[BT_ADDR_LE_STR_LEN];

  k_sem_give(&stop_uwb_sem);
  bt_addr_le_to_str(bt_conn_get_dst(conn), addr, sizeof(addr));

  printk("Disconnected: %s, reason 0x%02x %s", addr, reason,
         bt_hci_err_to_str(reason));

  if (auth_conn) {
    bt_conn_unref(auth_conn);
    auth_conn = NULL;
  }

  if (current_conn) {
    bt_conn_unref(current_conn);
    current_conn = NULL;
#ifdef CONFIG_DK_LIBRARY
    dk_set_led_off(CON_STATUS_LED);
#endif
  }

  mPeerInformation[0].ntf_cfg = QPPS_VALUE_NTF_OFF;
  mPeerInformation[0].deviceId = gInvalidDeviceId_c;
}

static void recycled_cb(void) {
  printk(
      "Connection object available from previous conn. Disconnect is "
      "complete!");
  advertising_start();
}

#ifdef CONFIG_BT_NUS_SECURITY_ENABLED
static void security_changed(struct bt_conn* conn, bt_security_t level,
                             enum bt_security_err err) {
  char addr[BT_ADDR_LE_STR_LEN];

  bt_addr_le_to_str(bt_conn_get_dst(conn), addr, sizeof(addr));

  if (!err) {
    LOG_INF("Security changed: %s level %u", addr, level);
  } else {
    LOG_WRN("Security failed: %s level %u err %d %s", addr, level, err,
            bt_security_err_to_str(err));
  }
}
#endif

BT_CONN_CB_DEFINE(conn_callbacks) = {
    .connected = connected,
    .disconnected = disconnected,
    .recycled = recycled_cb,
#ifdef CONFIG_BT_NUS_SECURITY_ENABLED
    .security_changed = security_changed,
#endif
};

#if defined(CONFIG_BT_NUS_SECURITY_ENABLED)
static void auth_passkey_display(struct bt_conn* conn, unsigned int passkey) {
  char addr[BT_ADDR_LE_STR_LEN];

  bt_addr_le_to_str(bt_conn_get_dst(conn), addr, sizeof(addr));

  LOG_INF("Passkey for %s: %06u", addr, passkey);
}

static void auth_passkey_confirm(struct bt_conn* conn, unsigned int passkey) {
  char addr[BT_ADDR_LE_STR_LEN];

  auth_conn = bt_conn_ref(conn);

  bt_addr_le_to_str(bt_conn_get_dst(conn), addr, sizeof(addr));

  LOG_INF("Passkey for %s: %06u", addr, passkey);

  if (IS_ENABLED(CONFIG_SOC_SERIES_NRF54HX) ||
      IS_ENABLED(CONFIG_SOC_SERIES_NRF54LX)) {
    LOG_INF("Press Button 0 to confirm, Button 1 to reject.");
  } else {
    LOG_INF("Press Button 1 to confirm, Button 2 to reject.");
  }
}

static void auth_cancel(struct bt_conn* conn) {
  char addr[BT_ADDR_LE_STR_LEN];

  bt_addr_le_to_str(bt_conn_get_dst(conn), addr, sizeof(addr));

  LOG_INF("Pairing cancelled: %s", addr);
}

static void pairing_complete(struct bt_conn* conn, bool bonded) {
  char addr[BT_ADDR_LE_STR_LEN];

  bt_addr_le_to_str(bt_conn_get_dst(conn), addr, sizeof(addr));

  LOG_INF("Pairing completed: %s, bonded: %d", addr, bonded);
}

static void pairing_failed(struct bt_conn* conn, enum bt_security_err reason) {
  char addr[BT_ADDR_LE_STR_LEN];

  bt_addr_le_to_str(bt_conn_get_dst(conn), addr, sizeof(addr));

  LOG_INF("Pairing failed conn: %s, reason %d %s", addr, reason,
          bt_security_err_to_str(reason));
}

static struct bt_conn_auth_cb conn_auth_callbacks = {
    .passkey_display = auth_passkey_display,
    .passkey_confirm = auth_passkey_confirm,
    .cancel = auth_cancel,
};

static void bt_receive_cb(struct bt_conn* conn, const uint8_t* const data,
                          uint16_t len) {
  char addr[BT_ADDR_LE_STR_LEN] = {0};

  bt_addr_le_to_str(bt_conn_get_dst(conn), addr, ARRAY_SIZE(addr));

  uint8_t conn_id = bt_conn_index(conn);

  printk("Received data from: %s, ID: %d\n", addr, conn_id);
  printk("data:");
  for (int i = 0; i < len; i++) {
    printk("%02x ", data[i]);
  }
  printk("\n");

  BleApp_ReceivedDataHandler(conn_id, data, len);
}

static struct bt_conn_auth_info_cb conn_auth_info_callbacks = {
    .pairing_complete = pairing_complete, .pairing_failed = pairing_failed};
#else
static struct bt_conn_auth_cb conn_auth_callbacks;
static struct bt_conn_auth_info_cb conn_auth_info_callbacks;
#endif

static struct bt_nus_cb nus_cb = {
    .received = bt_receive_cb,
};

void error(void) {
#ifdef CONFIG_DK_LIBRARY
  dk_set_leds_state(DK_ALL_LEDS_MSK, DK_NO_LEDS_MSK);
#endif

  while (true) {
    /* Spin for ever */
    k_sleep(K_MSEC(1000));
  }
}

#ifdef CONFIG_BT_NUS_SECURITY_ENABLED
static void num_comp_reply(bool accept) {
  if (accept) {
    bt_conn_auth_passkey_confirm(auth_conn);
    LOG_INF("Numeric Match, conn %p", (void*)auth_conn);
  } else {
    bt_conn_auth_cancel(auth_conn);
    LOG_INF("Numeric Reject, conn %p", (void*)auth_conn);
  }

  bt_conn_unref(auth_conn);
  auth_conn = NULL;
}

void button_changed(uint32_t button_state, uint32_t has_changed) {
  uint32_t buttons = button_state & has_changed;

  if (auth_conn) {
    if (buttons & KEY_PASSKEY_ACCEPT) {
      num_comp_reply(true);
    }

    if (buttons & KEY_PASSKEY_REJECT) {
      num_comp_reply(false);
    }
  }
}
#endif /* CONFIG_BT_NUS_SECURITY_ENABLED */

int senao_gpio_init(void) {
  if (!device_is_ready(status_led.port)) {
    return -1;
  }

  int ret = gpio_pin_configure_dt(&status_led, GPIO_OUTPUT_ACTIVE);
  if (ret < 0) {
    return -1;
  }

  return gpio_pin_set_dt(&status_led, 1);
}

static void configure_gpio(void) {
  int err;

#ifndef CONFIG_BT_NUS_SECURITY_ENABLED
  err = dk_buttons_init(button_changed);
  if (err) {
    LOG_ERR("Cannot init buttons (err: %d)", err);
  }
#endif /* CONFIG_BT_NUS_SECURITY_ENABLED */
       /*
         err = dk_leds_init();
         if (err) {
           LOG_ERR("Cannot init LEDs (err: %d)", err);
         }
       */
       /*
       err = senao_gpio_init();
       if (err) {
         LOG_ERR("Cannot init Senao LEDs (err: %d)", err);
       }
         */
}

int main(void) {
  int err;

  printk("Demo Nearby Interaction (BLE tracker)\n");

  configure_gpio();
  // tone_powerup();
  UWBDemo_Init();

  if (!tlvBuilderInit()) {
    printk("Failed to initialize TLV builder");
    goto initialize_ble;
  }

  if (!tlvMngInit()) {
    printk("Failed to initialize manager");
    goto initialize_ble;
  }

  k_thread_priority_set(k_current_get(), 5);
  device_init_handler();
  k_thread_priority_set(k_current_get(), 0);

initialize_ble:
  err = bt_enable(NULL);
  if (err) {
    error();
  }

  printf("Bluetooth initialized\n");

  k_sem_give(&ble_init_ok);

  if (IS_ENABLED(CONFIG_SETTINGS)) {
    settings_load();
  }

  err = bt_nus_init(&nus_cb);
  if (err) {
    LOG_ERR("Failed to initialize UART service (err: %d)", err);
    return 0;
  }

  k_work_init(&adv_work, adv_work_handler);
  advertising_start();

  task_nfc();
}

void ble_write_thread(void) {
  /* Don't go any further until BLE is initialized */
  k_sem_take(&ble_init_ok, K_FOREVER);
  struct uart_data_t nus_data = {
      .len = 0,
  };

  for (;;) {
    /* Wait indefinitely for data to be sent over bluetooth */
    struct uart_data_t* buf = k_fifo_get(&fifo_uart_rx_data, K_FOREVER);

    int plen = MIN(sizeof(nus_data.data) - nus_data.len, buf->len);
    int loc = 0;

    while (plen > 0) {
      memcpy(&nus_data.data[nus_data.len], &buf->data[loc], plen);
      nus_data.len += plen;
      loc += plen;

      if (nus_data.len >= sizeof(nus_data.data) ||
          (nus_data.data[nus_data.len - 1] == '\n') ||
          (nus_data.data[nus_data.len - 1] == '\r')) {
        if (bt_nus_send(NULL, nus_data.data, nus_data.len)) {
          LOG_WRN("Failed to send data over BLE connection");
        }
        nus_data.len = 0;
      }

      plen = MIN(sizeof(nus_data.data), buf->len - loc);
    }

    k_free(buf);
  }
}

K_THREAD_DEFINE(ble_write_thread_id, STACKSIZE, ble_write_thread, NULL, NULL,
                NULL, PRIORITY, 0, 0);
