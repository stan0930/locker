#include "App_Ble.h"

static const char *TAG = "App_Ble";

void App_Ble_Init(void)
{
    Dri_BLE_Init();
}

//重写蓝牙驱动提供弱函数
void App_Communication_RecvDataCb(uint8_t *data,uint16_t dataLen){
    //获取到的六位密码
    char pwd[7] = {0};
    memcpy(pwd,data+2,6);//"a:123456"
    //判断：开门，添加，删除【FLASH】
    switch(data[0]){
        case 'a'://开门
            esp_err_t err = Dri_NVS_FindKey(pwd);
            if (err==ESP_OK)
            {
                sayWithoutInt();
                sayDoorOpen();
                Int_BDR6120_OpenLock();
            }else{
                sayWithoutInt();
                sayVerifyFail();
            }
            break;
        case 'b'://添加密码
            esp_err_t err1 = Dri_NVS_WriteU8(pwd,1);
            if (err1 == ESP_OK)
            {
                sayWithoutInt();
                sayAddUser();
                sayWithoutInt();
                sayAddSucc();
            }else{
                sayWithoutInt();
                sayAddUser();
                sayWithoutInt();
                sayAddFail();
            }
            break;
        case 'c':
            break;
        default:
            break;
    }
}