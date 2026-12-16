#include "App_main.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"
#include "string.h"
#include "int_FPM383.h"
#include "App_Ble.h"
#include <stdio.h>
#define TAG "main"


TaskHandle_t task2 = NULL;




//按键任务
void key_scan_task(void *pvParameters);
//指纹任务
void finger_scan_task(void *pvParameters);
void app_main(void){

    App_main_Init();

    //初始化蓝牙
    App_Ble_Init();//有先后初始化顺序

    Int_WTN6170_SendByte(0xE3);

    //1.初始化FPM383，进入休眠状态
    Int_FPM383_Init();
    //2.测试FPM383
    Int_FPM383_Test();
    //再次休眠
    Int_FPM383_Sleep();
    //3.创建任务,用于监测用户是否按下按钮！
    xTaskCreate(key_scan_task, "key_scan_task", 4096, NULL, 5, NULL);

    //4.创建任务,用于检测用户手
    xTaskCreate(finger_scan_task, "finger_scan_task", 4096, NULL, 5, &task2);
}
//按键扫描
void key_scan_task(void *pvParameters){
    //用户输入的内容
    char user_input[50]={0};

    while(1){
        STATE_T state = App_main_GetUserInput(user_input, sizeof(user_input));

        switch (state)
        {
        case STATE_TIMEOUT:
            break;
        case STATE_OK:
            App_Main_Handler(user_input);
            break;
        case STATE_M:
            ESP_LOGE(TAG,"M");
            break;
        case STATE_TOO_LONG:
            sayWithoutInt();
            sayIllegalOperation();
            break;
        default:
            break;
        }

        //超时、按下M或收集结束后，清除本次输入
        memset(user_input,0,sizeof(user_input));
        vTaskDelay(50);
    }
}

//指纹扫描
void finger_scan_task(void *pvParameters){
    uint32_t val = 0;
    //此任务：添加指纹，删除指纹，验证指纹

    while(1){
        App_Main_finger_Handler();

        vTaskDelay(50);
    }
}

