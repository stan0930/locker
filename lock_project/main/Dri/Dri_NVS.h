#ifndef DRI_NVS_H
#define DRI_NVS_H
#include "nvs_flash.h"
#include "esp_log.h"

//1.FLASH初始化
void Dri_NVS_Init(void);
//2.输入字符串
esp_err_t Dri_NVS_WriteStr(char * key, char * val);
esp_err_t Dri_NVS_ReadStr(char * key, char buf[],size_t buf_len);//k buf缓冲区 缓冲区大小
//3.
#endif