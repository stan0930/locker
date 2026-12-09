#ifndef DRI_NVS_H
#define DRI_NVS_H
#include "nvs_flash.h"
#include "esp_log.h"

//1.FLASH初始化
void Dri_NVS_Init(void);
//2.输入字符串
esp_err_t Dri_NVS_WriteStr(char * key, char * val);
esp_err_t Dri_NVS_ReadStr(char * key, char buf[],size_t buf_len);//k buf缓冲区 缓冲区大小
//3.写入数字方法-存储普通用户密码
esp_err_t Dri_NVS_WriteU8(char * key, uint8_t val);
esp_err_t Dri_NVS_ReadU8(char * key, uint8_t *out_val);

//4.删除密码的方法
esp_err_t Dri_NVS_Delete(char * key);
//删除所有密码的方法
esp_err_t Dri_NVS_DeleteAll(void);

//5.查找密码的方法
esp_err_t Dri_NVS_FindPassword(char * key);

#endif