#ifndef INT_BDR6120_H
#define INT_BDR6120_H
#include "driver/gpio.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#define BDR_A GPIO_NUM_4
#define BDR_B GPIO_NUM_5

//1.初始化方法
void Int_BDR6120_Init(void);

void Int_BDR6120_OpenLock(void);

#endif