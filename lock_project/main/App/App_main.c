#include "App_main.h"
//收集用户输入内容
char first_buffer[50];
char second_buffer[50];
static const char *TAG = "App_main";

//添加管理员密码方法
static void App_main_AddAdminPassword(void);
//删除管理员密码方法
static void App_main_DeleteAdminPassword(void);

//此函数功能：验证管理员身份，成功，失败
static bool App_main_CheckAdmin(void);

//清除用户输入内容数据
static void App_main_ClearBuf(void);

//1.初始化
void App_main_Init(void){
    Int_BDR6120_Init();
    Int_WTN6170_Init();
    Int_SC12B_Init();
    Int_WS2812_Init();
    Dri_NVS_Init();
}

//2.获取用户按键输入的内容
STATE_T App_main_GetUserInput(char input_buf[], size_t capacity){
    if(capacity == 0){
        return STATE_TOO_LONG;
    }
    input_buf[0] = '\0';
    KEY_NUMBER_T key_numer = KEY_NO;
    //统计超时时间的次数 100次50ms约为5s
    uint8_t time_out = 0;
    //用户输入的内容索引
    size_t index = 0;
    bool too_long = false;

    while(1)
    {
        key_numer = Int_SC12B_GetKeyNumber();//获取按键编号

        //1.收集内容考虑超时问题
        if(key_numer == KEY_NO){
            time_out++;
            if (time_out >100)
            {
                //超时结束，关闭背光灯
                Int_WS2812_AllOff();
                return STATE_TIMEOUT;//超时退出函数，返回超时状态码
            }
        }
        else{
            //用户按下按键
            time_out = 0;

            //背光灯
            Int_WS2812_AllOff();
            Int_WS2812_LightOne(key_numer,red);

            //按键语音提示：水滴声音
            sayWithoutInt();//连码
            sayWaterDrop();

            //收集用户密码内容：不能#（结束），不能M（非法）
            if(key_numer == KEY_OK){
                //按下#，输入过长时不处理
                if(too_long){
                    return STATE_TOO_LONG;
                }
                return STATE_OK;
            }
            else if(key_numer == KEY_M){
                //按下M
                return STATE_M;
            }
            //收集用户输入内容
            if(index < capacity - 1){
                input_buf[index++] = key_numer + '0';//转换为字符
                input_buf[index] = '\0';
            }else{
                too_long = true;
            }
        }

        vTaskDelay(50);
    }
}

void App_Main_Handler(char buf[]){
    //buf:获取到用户输入内容
    uint16_t len = strlen(buf);
    if(len < 2){
        //输入内容：小于2位，既不是命令也不是密码
        sayWithoutInt();//连码
        sayIllegalOperation();
    }else if(len == 2){
        //00：添加管理员密码操作
        //01：删除管理员密码操作
        //10：添加普通密码操作
        //11：删除普通密码操作

        if(buf[0]=='0'&&buf[1]=='0'){
            //添加管理员密码操作
            ESP_LOGI(TAG,"命令：添加管理员密码");
            //1.先判断是否已有管理员密码
            //2.没有，进行语音提示，并进行添加操作，提示用户输入两次管理员密码，两次输入内容一致，才会把用户输入的密码添加到NVS中，
            //3.已有，不能进行添加管理员密码，语音提示，管理员已满！
            App_main_AddAdminPassword();

        }else if(buf[0]=='0'&&buf[1]=='1'){
            //删除管理员密码操作
            //1.管理员密码不存在，语音提示，非法操作
            //2.管理员密码存在，提示用户输入管理员密码
            //3.根据用户输入的密码与flash当中亦有的管理员密码进行对比，
            ESP_LOGI(TAG,"命令：删除管理员密码");
            App_main_DeleteAdminPassword();
        }else if(buf[0]=='1'&&buf[1]=='0'){
            //添加普通密码操作
            ESP_LOGW(TAG,"添加普通密码功能待实现");
        }else if(buf[0]=='1'&&buf[1]=='1'){
            //删除普通密码操作
            ESP_LOGW(TAG,"删除普通密码功能待实现");
        }else{
            sayWithoutInt();//连码
            sayIllegalOperation();
        }
    }else{
        ESP_LOGW(TAG,"密码开锁功能待实现");
    }
}

//添加管理员操作
static void App_main_AddAdminPassword(void){
    //1.先判断是否已有管理员密码
    //2.没有，进行语音提示，并进行添加操作，提示用户输入两次管理员密码，两次输入内容一致，才会把用户输入的密码添加到NVS中，
    //3.已有，不能进行添加管理员密码，语音提示，管理员已满！
    esp_err_t err = Dri_NVS_FindPassword("admin");
    if(err == ESP_OK){
        sayWithoutInt();//连码
        sayAdminfull();
        return;
    }
    else if(err == ESP_ERR_NVS_NOT_FOUND){
        //没有管理员密码，进行语音提示
        sayWithoutInt();//连码
        sayInputAdminPassword();

        //用户输入密码内容，第一次获取到！
        STATE_T state = App_main_GetUserInput(first_buffer, sizeof(first_buffer));//内置while(1)
        switch(state)
        {
            case STATE_TIMEOUT:
            case STATE_TOO_LONG:
                //输入超时或过长
                sayWithoutInt();//连码
                sayRetry();
                break;
            case STATE_OK:
                if(strlen(first_buffer) != 6){
                    sayWithoutInt();//连码
                    sayRetry();
                    break;
                }
                //提示用户输入第二次管理员密码
                sayWithoutInt();//连码
                sayInputAdminPasswordAgain();

                //第二次获取用户输入密码内容
                state = App_main_GetUserInput(second_buffer, sizeof(second_buffer));//内置while(1)
                switch(state)
                {
                    case STATE_TIMEOUT:
                    case STATE_TOO_LONG:
                        //输入超时或过长
                        sayWithoutInt();//连码
                        sayRetry();
                        break;
                    case STATE_OK:
                        //两次输入内容完整，比较两次输入密码是否一致
                        //两次内容一致：存储FLASH
                        //两次内容不一致：语音提示，两次输入密码不一致！
                        if(strcmp(first_buffer,second_buffer) == 0){
                            //两次输入密码一致
                            err = Dri_NVS_WriteStr("admin",first_buffer);
                            if(err == ESP_OK){
                                //添加成功
                                sayWithoutInt();//连码
                                sayAddAdmin();
                                sayWithoutInt();//连码
                                sayAddSucc();
                            }
                            else{
                                //添加失败
                                sayWithoutInt();//连码
                                sayRetry();
                            }
                        }
                        else{
                            //两次输入密码不一致
                            sayWithoutInt();//连码
                            sayRetry();
                        }

                        break;
                    case STATE_M:
                        //用户输入的密码包含M，不能添加管理员密码
                        sayWithoutInt();//连码
                        sayIllegalOperation();
                        break;
                    default:
                        break;
                }
                break;
            case STATE_M:
                //用户输入的密码包含M，不能添加管理员密码
                sayWithoutInt();//连码
                sayIllegalOperation();
                break;
            default:
                break;
        }
        //智能门锁项目：用户的密码存储在哪里？flash当中->nvs!
        //清除掉first_buffer和second_buffer中的内容
        App_main_ClearBuf();
    }else{
        ESP_LOGE(TAG,"查找管理员密码失败：%s",esp_err_to_name(err));
        sayWithoutInt();//连码
        sayRetry();
    }
}

static void App_main_ClearBuf(void){
    memset(first_buffer,0,sizeof(first_buffer));
    memset(second_buffer,0,sizeof(second_buffer));
}

static void App_main_DeleteAdminPassword(void){
    //1.管理员密码不存在，语音提示，非法操作
    //2.管理员密码存在，提示用户输入管理员密码，
    //3.根据用户输入密码与flash当中已有管理员密码进行对比，
    esp_err_t err = Dri_NVS_FindPassword("admin");
    if(err == ESP_ERR_NVS_NOT_FOUND){
        sayWithoutInt();//连码
        sayIllegalOperation();
        return;
    }else if(err != ESP_OK){
        ESP_LOGE(TAG,"查找管理员密码失败：%s",esp_err_to_name(err));
        sayWithoutInt();//连码
        sayRetry();
        return;
    }else{
        //校验管理员身份
        bool result = App_main_CheckAdmin();
        if(result){
            //已有的FLASH管理员密码干掉
            err = Dri_NVS_Delete("admin");
            if(err == ESP_OK){
                //删除成功
                sayWithoutInt();//连码
                sayDelAdmin();
                sayWithoutInt();//连码
                sayDelSucc();
            }
            else{
                //删除失败
                sayWithoutInt();//连码
                sayDelFail();
            }
        }else{
            sayWithoutInt();//连码
            sayVerifyFail();
        }
    }
}

//校验管理员身份
static bool App_main_CheckAdmin(void){
    sayWithoutInt();//连码
    sayInputAdminPassword();
    //获取用户输入内容
    STATE_T state = App_main_GetUserInput(first_buffer, sizeof(first_buffer));

    switch(state)
    {
        case STATE_TIMEOUT:
            //我让你输入六位密码，其中一位输入的时间超时！
            App_main_ClearBuf();
            return false;
        case STATE_OK:
            //用户输入的密码完整，进行校验
            char admin_flash_password[sizeof(first_buffer)]; //从flash当中读取管理员密码
            esp_err_t err = Dri_NVS_ReadStr("admin",admin_flash_password,sizeof(admin_flash_password));

            if(err == ESP_OK && strcmp(first_buffer,admin_flash_password) == 0){
                App_main_ClearBuf();
                return true;
            }
            App_main_ClearBuf();
            return false;
        case STATE_M:
        case STATE_TOO_LONG:
            App_main_ClearBuf();
            return false;
        default:
            break;
    }
    App_main_ClearBuf();
    return false;
}
