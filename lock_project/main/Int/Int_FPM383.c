#include "int_FPM383.h"

// 缓冲区大小
#define FPM383_RECV_BUF_SIZE 1024
// 接收FPM383应答的缓冲区
uint8_t FPM383_RECVBUF[FPM383_RECV_BUF_SIZE] = {0};
static const char *TAG = "Int_FPM383";

// Int_FPM383.c：唯一的定义
volatile uint8_t FPM383_Flag = 0;

// 串口发送数据函数
static void Int_FPM383_SendData(uint8_t *data, size_t len);
// 串口接收数据函数
static void Int_FPM383_ReceiveData(uint32_t len, TickType_t time_out);

static void Int_FPM383_CheckSum(uint8_t *data, size_t len);

// 串口1发送数据的函数
static void Int_FPM383_SendData(uint8_t *data, size_t len)
{
    uart_write_bytes(UART_NUM_1, data, len);
}
// 串口1接收数据的函数
static void Int_FPM383_ReceiveData(uint32_t len, TickType_t time_out)
{
    // 在每一次接收缓冲区，接收新的应答的数据清空数据
    memset(FPM383_RECVBUF, 0xFF, FPM383_RECV_BUF_SIZE); // 确认码‘0’是成功，所以我们用‘0xFF’填充缓冲区，方便后续判断

    // 接收数据
    uart_read_bytes(UART_NUM_1, FPM383_RECVBUF, len, time_out);
}

static void Int_FPM383_CheckSum(uint8_t *data, size_t len)
{
    uint16_t sum = 0;
    for (int i = 6; i < len - 2; i++)
    {
        sum += data[i];
    }
    data[len - 2] = (sum >> 8) & 0xFF;
    data[len - 1] = sum & 0xFF;
}
// 外部中断10中断服务程序，用于接收FPM383的应答
static void FPM383_ISR_Handler(void *arg)
{
    FPM383_Flag = 1;
    ESP_DRAM_LOGI(TAG, "FPM383_ISR_Handler");

}

void Int_FPM383_Init(void)
{
    // 1串口相关配置
    uart_config_t uart_config = {
        .baud_rate = 57600,                    // 波特率
        .data_bits = UART_DATA_8_BITS,         // 数据位
        .parity = UART_PARITY_DISABLE,         // 校验位
        .stop_bits = UART_STOP_BITS_1,         // 停止位
        .flow_ctrl = UART_HW_FLOWCTRL_DISABLE, // 硬件流控无
        .source_clk = UART_SCLK_DEFAULT,       // 时钟源默认
    };

    // 2安装串口配置
    uart_driver_install(UART_NUM_1, FPM383_RECV_BUF_SIZE * 2, 0, 0, NULL, 0);
    // 3初始化串口1
    uart_param_config(UART_NUM_1, &uart_config);
    // 4指定串口1收发数据的引脚
    uart_set_pin(UART_NUM_1, FPM383_TX, FPM383_RX, UART_PIN_NO_CHANGE, UART_PIN_NO_CHANGE);

    // 5给FPM383供电使用CMU的P8引脚，上电拉低，断电拉高
    gpio_config_t io_config = {
        // 推挽输出
        .pin_bit_mask = (1ULL << FPM383_EN),
        .mode = GPIO_MODE_OUTPUT,              // 输出模式
        .pull_up_en = GPIO_PULLUP_DISABLE,     // 上拉电阻禁用
        .pull_down_en = GPIO_PULLDOWN_DISABLE, // 下拉电阻禁用
        .intr_type = GPIO_INTR_DISABLE,        // 中断类型禁用
    };
    gpio_config(&io_config);
    gpio_set_level(FPM383_EN, 0); // 上电拉低，断电拉高

    // 6.P10 开启外部中断 ，相关配置
    gpio_config_t io_config1 = {
        .intr_type = GPIO_INTR_POSEDGE,       // 上升沿触发
        .mode = GPIO_MODE_INPUT,              // 输入模式
        .pin_bit_mask = (1ULL << FPM383_INT), // 中断引脚
        .pull_down_en = 1,                    // 下拉电阻使能
        .pull_up_en = 0,
    };
    gpio_config(&io_config1);

    // 安装中断服务
    gpio_install_isr_service(0);
    // 添加中断服务函数
    gpio_isr_handler_add(FPM383_INT, FPM383_ISR_Handler, NULL);

    // 屏蔽中断服务P10
    gpio_intr_disable(FPM383_INT);

    vTaskDelay(150);

    // 休眠
    Int_FPM383_Sleep();
}

void Int_FPM383_Test(void)
{
    // 1.准备要发送的命令：小弟我需要看一下序列号
    uint8_t cmd[13] = {
        0xEF, 0x01,             // 包头
        0xFF, 0xFF, 0xFF, 0xFF, // 设备地址
        0x01,                   // 包标识
        0x00, 0x04,             // 包长度
        0x34,                   // 指令码
        0x00,                   // 参数
        0x00, 0x39              // 校验和
    };
    // 2.通过串口一发送命令
    Int_FPM383_SendData(cmd, sizeof(cmd));
    // 3.接收应答数据
    Int_FPM383_ReceiveData(44, 2000);

    // 查看序列号
    if (FPM383_RECVBUF[9] == 0x00)
    {
        for (int i = 10; i < 42; i++)
        {
            ESP_LOGI(TAG, "%02X ", FPM383_RECVBUF[i]);
        }
        ESP_LOGI(TAG, "----------------------------------------------");
    }
    else
    {
        ESP_LOGE(TAG, "序列号获取失败");
    }
}

void Int_FPM383_Sleep(void)
{
    // 休眠指令
    uint8_t cmd[12] = {
        0xEF, 0x01,             // 包头
        0xFF, 0xFF, 0xFF, 0xFF, // 设备地址
        0x01,                   // 包标识
        0x00, 0x03,             // 包长度
        0x33,                   // 指令码
        0x00, 0x37              // 校验和
    };
    // 休眠命令有的时候发送一次不会进入休眠状态，多发送几次
    do
    {
        Int_FPM383_SendData(cmd, sizeof(cmd));
        Int_FPM383_ReceiveData(12, 2000);
    } while (FPM383_RECVBUF[9] != 0x00);

    // 再开启外部中断P10
    gpio_intr_enable(FPM383_INT);

    // 终止条件：确认码为0x00，说明休眠成功
    ESP_LOGE(TAG, "休眠成功");
}

/***********注册指纹+添加指纹需要的函数*********************/
// 读取索引表，获取注册指纹的序列id号
uint16_t Int_FPM383_GetIndexTableGetMinID(void)
{
    // 读取索引表的命令
    uint8_t cmd[13] = {
        0xEF, 0x01,             // 包头
        0xFF, 0xFF, 0xFF, 0xFF, // 设备地址
        0x01,                   // 包标识
        0x00, 0x04,             // 包长度
        0x1F,                   // 指令码
        0x00,                   // 索引表页码
        '\0', '\0'              // 校验和
    };
    // 算好了命令的校验和
    Int_FPM383_CheckSum(cmd, sizeof(cmd));
    // 发送命令
    Int_FPM383_SendData(cmd, sizeof(cmd));
    // 接收索引表应答数据
    Int_FPM383_ReceiveData(44, 2000);

    if (FPM383_RECVBUF[9] == 0x00)
    {

        // 外层循环，找字节
        for (uint8_t i = 0; i < 32; i++)
        {
            uint8_t index_byte = FPM383_RECVBUF[i + 10];
            // 内层循环找每一位
            for (uint8_t j = 0; j < 8; j++)
            {
                // 说明最低位是1，有指纹
                if (index_byte & 0x01)
                {
                    index_byte >>= 1;
                }
                else
                {
                    // 说明最低位是0，没有指纹
                    return i * 8 + j;
                }
            }
        }
    }
    return 0xFF;
}

esp_err_t Int_FPM383_RegisterFinger(uint16_t reg_id)
{

    // 添加指纹的命令
    uint8_t cmd[17] = {
        0xEF, 0x01,             // 包头
        0xFF, 0xFF, 0xFF, 0xFF, // 设备地址
        0x01,                   // 包标识
        0x00, 0x08,             // 包长度
        0x31,                   // 指令码
        '\0', '\0',             // ID
        0x01,                   // 录入次数
        0x00, 0x33,             // 参数
        '\0', '\0'              // 校验和
    };

    cmd[10] = (reg_id >> 8) & 0xFF;
    cmd[11] = reg_id & 0xFF;

    // 计算校验和
    Int_FPM383_CheckSum(cmd, sizeof(cmd));

    // 小bug，要先取消4次
    Int_FPM383_CancelRegister();
    Int_FPM383_CancelRegister();
    Int_FPM383_CancelRegister();
    Int_FPM383_CancelRegister();

    // 发送命令：一站式注册指令
    Int_FPM383_SendData(cmd, sizeof(cmd));

    // 接收应答数据（多个应答,接多次）
    do
    {
        Int_FPM383_ReceiveData(14, 2000);
        if (FPM383_RECVBUF[9] != 0x00)
        {
            return ESP_FAIL;
        }
    } while (FPM383_RECVBUF[10] != 0x06); // 06是最后一个包的参数

    return ESP_OK;
}

void Int_FPM383_CancelRegister(void)
{
    uint8_t cmd[12] = {
        0xEF, 0x01,             // 包头
        0xFF, 0xFF, 0xFF, 0xFF, // 设备地址
        0x01,                   // 包标识
        0x00, 0x03,             // 包长度
        0x30,                   // 指令码
        '\0', '\0'              // 校验和
    };

    // 计算校验和
    Int_FPM383_CheckSum(cmd, sizeof(cmd));

    // 发送取消命令
    do
    {
        // 发送取消命令
        Int_FPM383_SendData(cmd, sizeof(cmd));
        // 接收应答数据
        Int_FPM383_ReceiveData(12, 2000);
    } while (FPM383_RECVBUF[9] != 0x00); // 确认码为0x00说明取消注册成功
}

/***********验证指纹*************************************/

esp_err_t Int_FPM383_VerifyFinger(void)
{
    // 验证指纹命令
    uint8_t cmd[17] = {
        0xEF, 0x01,             // 包头
        0xFF, 0xFF, 0xFF, 0xFF, // 设备地址
        0x01,                   // 包标识
        0x00, 0x08,             // 包长度
        0x32,                   // 指令码
        0x03,                   // 分数等级
        0xFF, 0xFF,             // ID:当前指纹与FPM383的指纹库全部匹配
        0x00, 0x07,             // 参数:只返回最后的应答包，只要接收一次即可
        '\0', '\0'              // 校验和
    };

    // 计算校验和
    Int_FPM383_CheckSum(cmd, sizeof(cmd));

    // 发送验证指纹命令
    Int_FPM383_SendData(cmd, sizeof(cmd));

    // 接收应答数据
    Int_FPM383_ReceiveData(17, 2000);

    // 验证是成功还是失败
    // 判断确认码
    if (FPM383_RECVBUF[9] == 0x00)
    {
        return ESP_OK;
    }
    return ESP_FAIL;
}

/*************删除指纹*************************************/
uint8_t Int_FPM383_getDelID(void)
{
    // 验证指纹命令
    uint8_t cmd[17] = {
        0xEF, 0x01,             // 包头
        0xFF, 0xFF, 0xFF, 0xFF, // 设备地址
        0x01,                   // 包标识
        0x00, 0x08,             // 包长度
        0x32,                   // 指令码
        0x03,                   // 分数等级
        0xFF, 0xFF,             // ID:当前指纹与FPM383的指纹库全部匹配
        0x00, 0x07,             // 参数:只返回最后的应答包，只要接收一次即可
        '\0', '\0'              // 校验和
    };

    // 计算校验和
    Int_FPM383_CheckSum(cmd, sizeof(cmd));

    // 发送验证指纹命令
    Int_FPM383_SendData(cmd, sizeof(cmd));

    // 接收应答数据
    Int_FPM383_ReceiveData(17, 2000);

    // 获取到要删除指纹的ID
    if (FPM383_RECVBUF[9] == 0x00)
    {
        return FPM383_RECVBUF[12];
    }
    return 0xFF;
}

esp_err_t Int_FPM383_DeleteFinger(uint8_t delID)
{
    // 删除指纹的命令
    uint8_t cmd[16] = {
        0xEF, 0x01,             // 包头
        0xFF, 0xFF, 0xFF, 0xFF, // 设备地址
        0x01,                   // 包标识
        0x00, 0x07,             // 包长度
        0x0C,                   // 指令码
        0x00, '\0',             // 删除指纹的ID
        0x00, 0x01,             // 参数:删一个指纹
        '\0', '\0'              // 校验和
    };

    cmd[11] = delID;
    // 计算校验和
    Int_FPM383_CheckSum(cmd, sizeof(cmd));
    // 发送删除指纹命令
    Int_FPM383_SendData(cmd, sizeof(cmd));
    // 接收应答数据
    Int_FPM383_ReceiveData(12, 2000);
    // 判断确认码
    if (FPM383_RECVBUF[9] == 0x00)
    {
        return ESP_OK;
    }
    return ESP_FAIL;
}

/*************删除全部指纹*************************************/
esp_err_t Int_FPM383_DeleteAllFinger(void)
{
    // 删除指纹库
    uint8_t cmd[12] = {
        0xEF, 0x01,
        0xFF, 0xFF, 0xFF, 0xFF, // 设备地址
        0x01,                   // 包标识
        0x00, 0x03,             // 包长度
        0x0D,                   // 指令码
        0x00, 0x11              // 校验和
    };

    // 发送删除指纹库命令
    Int_FPM383_SendData(cmd, sizeof(cmd));
    // 接收应答数据
    Int_FPM383_ReceiveData(12, 2000);
    // 判断确认码
    if (FPM383_RECVBUF[9] == 0x00)
    {
        return ESP_OK;
    }
    return ESP_FAIL;
}
