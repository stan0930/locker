#include <stdio.h>
#include "Int_BDR6120.h"
#include "Int_WTN6170.h"
#include "driver/i2c.h"
#include "Int_SC12B.h"
#include "esp_log.h"
#include "Int_WS2812.h"

static const char *TAG = "main";


void app_main(void)
{
    Int_SC12B_Init();
    Int_WS2812_Init();
    //开启循环
    while(1)
    {
        KEY_NUMBER_T key_number = Int_SC12B_GetKeyNumber();
        if(key_number != KEY_NO)
        {   
            //将全部LED灯关闭
            Int_WS2812_AllOff();
            //将当前按键对应的LED灯点亮
            Int_WS2812_LightOne(key_number, (uint8_t[]){255, 0, 0});
        }
        vTaskDelay(100);//100ms执行一次，避免占用CPU资源
    }
}
