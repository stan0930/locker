#include "Dri_NVS.h"
//句柄
nvs_handle_t nvs_handle1;
static const char *TAG = "Dri_NVS";
void Dri_NVS_Init(void){
    //1.初始化FLASH
    esp_err_t ret = nvs_flash_init();
    //2.初始化失败
    if(ret==ESP_ERR_NVS_NO_FREE_PAGES || ret==ESP_ERR_NVS_NEW_VERSION_FOUND){
        nvs_flash_erase();
        nvs_flash_init();
    }

    //3.FLASH->NVS分区申请一块空间，能读能写
    esp_err_t ret1 = nvs_open("user_pwd", NVS_READWRITE, &nvs_handle1);
    if(ret1==ESP_OK){
        ESP_LOGI(TAG, "初始化成功");
    }else{
        ESP_LOGE(TAG, "初始化失败");
    }
}

esp_err_t Dri_NVS_WriteStr(char * key, char * val){
    //1.写入字符串
    esp_err_t ret = nvs_set_str(nvs_handle1, key, val);
    if(ret == ESP_OK){
        ret = nvs_commit(nvs_handle1);
    }
    return ret;
}

esp_err_t Dri_NVS_ReadStr(char * key, char buf[],size_t buf_len){
    //1.读取字符串
    esp_err_t ret = nvs_get_str(nvs_handle1, key, buf, &buf_len);
    return ret;
}

esp_err_t Dri_NVS_WriteU8(char *key, uint8_t val)
{
    esp_err_t ret = nvs_set_u8(nvs_handle1, key, val);

    if (ret == ESP_OK) {
        ret = nvs_commit(nvs_handle1);
    }

    return ret;
}

esp_err_t Dri_NVS_ReadU8(char * key, uint8_t *out_val){
    esp_err_t ret = nvs_get_u8(nvs_handle1, key, out_val);
    return ret;
}

esp_err_t Dri_NVS_Delete(char * key){
    esp_err_t ret = nvs_erase_key(nvs_handle1, key);
    if(ret == ESP_OK){
        ret = nvs_commit(nvs_handle1);
    }
    return ret;
}

esp_err_t Dri_NVS_DeleteAll(void){
    esp_err_t ret = nvs_erase_all(nvs_handle1);
    return ret;
}

esp_err_t Dri_NVS_FindKey(char * key){
    esp_err_t ret = nvs_find_key(nvs_handle1, key, NULL);
    return ret;
}
