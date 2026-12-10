#include "Int_SC12B.h"
#include "esp_log.h"
static char *TAG = "Int_SC12B";


//用户是否按下按键的标志
static bool is_key_down = false;//中断的标志位

//读取数据方法
static uint8_t Int_SC12B_ReadByte(uint8_t reg_addr);
//写入数据方法
static void Int_SC12B_WriteByte(uint8_t reg_addr, uint8_t reg_data);

//外部中断： STM32中断服务程序名字固定，ESP32中断服务程序名字可以自定义
void  gpio_isr_handler(void *arg){
    //ESP_LOGI/W/E/D/I/F 不能在中断服务程序中使用，否则会导致中断服务程序执行时间过长，导致中断服务程序被其他中断服务程序抢占
    //ESP_LOGW(TAG, "gpio_isr_handler");
    // ESP_DRAM_LOGW(TAG, "gpio_isr_handler");
    is_key_down = true;
}



void Int_SC12B_Init(void)
{
    //1.I2C初始化
    i2c_config_t i2c_config = {
        .mode = I2C_MODE_MASTER,//MCU->ESP32C3作为主设备
        .sda_io_num = SC12B_SDA,
        .scl_io_num = SC12B_SCL,
        .sda_pullup_en = GPIO_PULLUP_ENABLE,//开启上拉电阻
        .scl_pullup_en = GPIO_PULLUP_ENABLE,//开启上拉电阻
        .master.clk_speed = I2C_MASTER_FREQ_HZ,//I2C时钟频率400kHz
    };
    //I2C初始化
    i2c_param_config(I2C_NUM_0, &i2c_config);
    //安装i2c驱动
    //1.安装I2C驱动 2.主模式 3.从模式才需要收发缓冲区[指定缓冲区大小] 4.优先级！
    i2c_driver_install(I2C_NUM_0, i2c_config.mode, 0, 0, 0);

    //3.P0引脚开启外部中断，可以感知用户是否按下按键！
    gpio_config_t io_config = {
        .intr_type = GPIO_INTR_POSEDGE,//P0引脚开启外部中断，上升沿触发中断
        .pin_bit_mask = (1ULL << SC12B_INT),//只配置P0引脚
        .mode = GPIO_MODE_INPUT,//输入模式
        .pull_down_en = GPIO_PULLDOWN_ENABLE,//开启下拉电阻
        .pull_up_en = GPIO_PULLUP_DISABLE,//关闭上拉电阻
    };

    gpio_config(&io_config);
    //开启中断服务程序，设置中断优先级！
    //0~6：数值越高优先级越高
    gpio_install_isr_service(0);

    //设置中断服务程序
    gpio_isr_handler_add(SC12B_INT, gpio_isr_handler, NULL);

    //调整一下按键灵敏度
    Int_SC12B_WriteByte(0x00, 0x15);
    Int_SC12B_WriteByte(0x01, 0x15);

    
}

//读取数据方法
static uint8_t Int_SC12B_ReadByte(uint8_t reg_addr){
    //伪写一次，真读一次
    uint8_t reg_data = 0;
    //1.使用哪个I2C读取，I2C0 2.从机地址，3.假装要写入寄存器地址 4.假装写入长度 5.读取数据 6.读取一个字节 7.超时时间
    i2c_master_write_read_device(I2C_NUM_0, SC12B_ADDR, &reg_addr, 1, &reg_data, 1, 1000);
    return reg_data;
}

static void Int_SC12B_WriteByte(uint8_t reg_addr, uint8_t data){
    uint8_t write_buffer[2] = {reg_addr,data};
    //1.使用I2C0给从设备写入数据  2.从机地址(七位) 3.写入数据{从设备寄存器地址 + 写入数据} 4.写入长度 5.超时时间
    i2c_master_write_to_device(I2C_NUM_0, SC12B_ADDR, write_buffer, sizeof(write_buffer), 1000);
}

KEY_NUMBER_T Int_SC12B_GetKeyNumber(void){
    if(is_key_down){//中断标志位为true，说明用户按下按键了
    uint8_t output1 = Int_SC12B_ReadByte(0x08);
    uint8_t output2 = Int_SC12B_ReadByte(0x09);
    KEY_NUMBER_T key_number = KEY_NO;
    uint16_t result = (output1 << 8) | output2;
    switch(result)
    {
    case 0X8000:
        key_number = KEY_0;
        break;
    case 0X4000:
        key_number = KEY_1;
        break;
    case 0X2000:
        key_number = KEY_2;
        break;
    case 0X1000:
        key_number = KEY_3;
        break;
    case 0X0800:
        key_number = KEY_7;
        break;
    case 0X0400:
        key_number = KEY_5;
        break;
    case 0X0200:
        key_number = KEY_6;
        break;
    case 0X0100:
        key_number = KEY_4;
        break;
    case 0X080:
        key_number = KEY_M;
        break;
    case 0X040:
        key_number = KEY_8;
        break;
    case 0X020:
        key_number = KEY_9;
        break;
    case 0X010:
        key_number = KEY_OK;
        break;
    }
        is_key_down = false;
        return key_number;
    }
    return KEY_NO;
}
