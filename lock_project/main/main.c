#include "App_main.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"
#include "string.h"

#define TAG "main"
#include <stdio.h>

void key_scan_task(void *pvParameters);
void app_main(void){
    App_main_Init();

    //2.创建任务,用于监测用户是否按下按钮！
    xTaskCreate(key_scan_task, "key_scan_task", 4096, NULL, 5, NULL);
}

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
