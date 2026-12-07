#ifndef __INT_WTN6170_H__
#define __INT_WTN6170_H__
#include "driver/gpio.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_rom_sys.h"//提供微秒级延时函数esp_rom_sys_delay_us()

#define WTN_DATA GPIO_NUM_9
#define WTN_DATA_H gpio_set_level(WTN_DATA, 1)//拉高
#define WTN_DATA_L gpio_set_level(WTN_DATA, 0)//拉低

//1.初始化WTN6170
void Int_WTN6170_Init(void);

//2.发送数据(语音地址 + 命令)
void Int_WTN6170_SendByte(uint8_t byte);
#endif