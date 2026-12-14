#ifndef LINT_FPM383_H
#define LINT_FPM383_H
#include "driver/uart.h"
#include "driver/gpio.h"
#include "string.h"
#include "esp_log.h"
//使能开关
#define FPM383_EN GPIO_NUM_8
#define FPM383_RX GPIO_NUM_20
#define FPM383_TX GPIO_NUM_21
#define FPM383_INT GPIO_NUM_10

//表示用户手指是否放上来：0没放上来，1已放上来指纹
// int_FPM383.h：只声明
extern volatile uint8_t FPM383_Flag;


//初始化
void Int_FPM383_Init(void);

//测试函数，测试是否能正常接收数据
void Int_FPM383_Test(void);

//3.FPM383进入休眠状态
void Int_FPM383_Sleep(void);



/***********注册指纹+添加指纹需要的函数*********************/
//int16_t 获取注册指纹的ID编号
uint16_t Int_FPM383_GetIndexTableGetMinID(void);
//esp_err_t注册指纹成功还是失败
esp_err_t Int_FPM383_RegisterFinger(uint16_t reg_id);
//取消注册指令
void Int_FPM383_CancelRegister(void);


//***********验证指纹*************************************/
//验证指纹
esp_err_t Int_FPM383_VerifyFinger(void);

//***********删除指纹*************************************/
//删除指纹
uint8_t Int_FPM383_getDelID(void);

//删除指纹的方法
esp_err_t Int_FPM383_DeleteFinger(uint8_t delID);

//删除全部指纹
esp_err_t Int_FPM383_DeleteAllFinger(void);




#endif