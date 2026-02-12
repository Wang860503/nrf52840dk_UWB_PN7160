/* TLV includes */
#include "TLV_Types_i.h"
#include "stdio.h"

/************************************************************************************
*************************************************************************************
* Private functions prototypes
*************************************************************************************
************************************************************************************/

/* Gatt and Att callbacks */

void BleApp_ReceivedDataHandler(deviceId_t deviceId, uint8_t* aValue,
                                uint16_t valueLength) {
  tlvRecv((uint8_t)deviceId, UWB_HIF_BLE, aValue, valueLength);
}