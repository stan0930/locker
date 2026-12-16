#ifndef APP_BLE_H
#define APP_BLE_H
#include "Dri_BLE.h"
#include "stdint.h"
#include "esp_log.h"
#include "string.h"
#include "Dri_NVS.h"
#include "esp_err.h"
#include "Int_BDR6120.h"//开锁
#include "Int_WTN6170.h"//语音模块

void App_Ble_Init(void);



#endif