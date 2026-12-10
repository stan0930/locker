#include "Int_WTN6170.h"

void Int_WTN6170_Init(void)
{
    //1.P9引脚对应的初始化
    gpio_config_t io_config = {
        .intr_type = GPIO_INTR_DISABLE,//不需要外部中断
        .mode = GPIO_MODE_OUTPUT,//输出模式
        .pull_up_en = GPIO_PULLUP_DISABLE,//不使用上拉电阻
        .pull_down_en = GPIO_PULLDOWN_DISABLE,//不使用下拉电阻
        .pin_bit_mask = (1ULL<< WTN_DATA),//只配置WTN_DATA引脚
    };
    gpio_config(&io_config);

    //默认P9引脚为高电平
    WTN_DATA_H;

}

void Int_WTN6170_SendByte(uint8_t byte){
    WTN_DATA_L;
    vTaskDelay(5);

    //传输语音地址 + 命令【八位数据，低位先行】
    for(uint8_t i = 0; i < 8; i++){
        if((byte & (1 << i))){
            //发送的每一位数据：P9引脚高低电平比例去表示 3：1 高 1：3 低
            WTN_DATA_H;
            esp_rom_delay_us(600);
            WTN_DATA_L;
            esp_rom_delay_us(200);
        }else{
            WTN_DATA_H;
            esp_rom_delay_us(200);
            WTN_DATA_L;
            esp_rom_delay_us(600);
        }
    }

    WTN_DATA_H;//发送完成，拉高,下次通讯默认高电平
    vTaskDelay(3);//留出至少2ms的字节间隔
}
