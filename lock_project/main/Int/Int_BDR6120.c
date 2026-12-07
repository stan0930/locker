#include "Int_BDR6120.h"

//待命状态
static void Int_BDR6120_Standby(void);
//前进状态
static void Int_BDR6120_Forward(void);
//后退状态
static void Int_BDR6120_Backward(void);
//刹车状态
static void Int_BDR6120_Brake(void);

//待命状态
static void Int_BDR6120_Standby(void){
    //设置P4与P5引脚为低电平
    gpio_set_level(BDR_A,0);
    gpio_set_level(BDR_B,0);
}
//前进状态
static void Int_BDR6120_Forward(void){
    //设置P4引脚为高电平，P5引脚为低电平
    gpio_set_level(BDR_A,1);
    gpio_set_level(BDR_B,0);
}
//后退状态
static void Int_BDR6120_Backward(void){
    //设置P4引脚为低电平，P5引脚为高电平
    gpio_set_level(BDR_A,0);
    gpio_set_level(BDR_B,1);
}
//刹车状态
static void Int_BDR6120_Brake(void){
    //设置P4与P5引脚为高电平
    gpio_set_level(BDR_A,1);
    gpio_set_level(BDR_B,1);
}



//1.初始化函数
void Int_BDR6120_Init(void){
    //GPIO初始化
    gpio_config_t io_config = {
        .intr_type = GPIO_INTR_DISABLE,//P4与P5引脚不需要外部中断
        .mode = GPIO_MODE_OUTPUT,
        .pull_down_en =0,
        .pull_up_en=0,
        .pin_bit_mask = (1<<BDR_A)|(1<<BDR_B),//P4与P5引脚


    };
    gpio_config(&io_config);

    //2.设置初始状态为待命状态
    Int_BDR6120_Standby();
}
//开锁方法
void Int_BDR6120_OpenLock(void){

    //电机前进
    Int_BDR6120_Forward();
    vTaskDelay(1000);

    //刹车刹车状态
    Int_BDR6120_Brake();
    vTaskDelay(1000);

    //电机后退
    Int_BDR6120_Backward();
    vTaskDelay(1000);

    //电机确定把门锁上了，刹车停止
    Int_BDR6120_Standby();
    vTaskDelay(1000);
}