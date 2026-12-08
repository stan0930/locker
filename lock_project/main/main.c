#include <stdio.h>
#include "Int_BDR6120.h"
#include "Int_WTN6170.h"
#include "driver/i2c.h"
#include "Int_SC12B.h"
#include "esp_log.h"
static const char *TAG = "main";


void app_main(void)
{
    Int_SC12B_Init();
    while(1)
    {
        KEY_NUMBER_T key_number = Int_SC12B_GetKeyNumber();
        if(key_number != KEY_NO)
        {
            ESP_LOGE(TAG, "key_number: %d", key_number);
        }
        vTaskDelay(100);//100ms执行一次，避免占用CPU资源
    }
}
