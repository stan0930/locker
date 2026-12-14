#ifndef APP_MAIN_H
#define APP_MAIN_H
#include "Int_BDR6120.h"//电机
#include "Int_WTN6170.h"//语音包
#include "Int_SC12B.h"//按钮
#include "Int_WS2812.h"//背光灯
#include "Dri_NVS.h"//NVS
#include "esp_log.h"
#include "string.h"
#include "esp_err.h"
#include "Int_FPM383.h"


typedef enum{
    //超时
    STATE_TIMEOUT,
    //判断按下#
    STATE_OK,
    //判断按下M
    STATE_M,
    //输入过长
    STATE_TOO_LONG,
}STATE_T;

//1.应用初始化方法
void App_main_Init(void);

//2.获取用户输入的内容
STATE_T App_main_GetUserInput(char input_buf[], size_t capacity);

//3.根据用户输入内容，做出判断要么开门，要么
void App_Main_Handler(char buf[]);

//4.任务二
void App_Main_finger_Handler(void);
#endif
