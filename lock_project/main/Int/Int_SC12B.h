#ifndef INT_SC12B_H
#define INT_SC12B_H
#include "driver/i2c.h"
#include "driver/gpio.h"
//I2C通讯的速度：400khz
#define I2C_MASTER_FREQ_HZ 400000

#define SC12B_INT GPIO_NUM_0
#define SC12B_SDA GPIO_NUM_2
#define SC12B_SCL GPIO_NUM_1

//从机地址
#define SC12B_ADDR 0x42

//定义按键编号类型
typedef enum{
    KEY_0,
    KEY_1,
    KEY_2,
    KEY_3,
    KEY_4,
    KEY_5,
    KEY_6,
    KEY_7,
    KEY_8,
    KEY_9,
    KEY_OK,
    KEY_M,
    KEY_NO
}KEY_NUMBER_T;

//初始化方法
void Int_SC12B_Init(void);
//获取按键编号
KEY_NUMBER_T Int_SC12B_GetKeyNumber(void);





#endif