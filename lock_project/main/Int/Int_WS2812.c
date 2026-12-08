#include "Int_WS2812.h"
led_strip_handle_t led_strip;

//颜色:三色素


//1.灯带初始化方法
void Int_WS2812_Init(void){
    // 灯带相关的配置
    led_strip_config_t strip_config = {
        .strip_gpio_num = LED_STRIP_GPIO_PIN,                    // 控制灯带的GPIO引脚编号:p6
        .max_leds = LED_STRIP_LED_COUNT,                         // 灯带上有多少LED灯:12
        .led_model = LED_MODEL_WS2812,                           // LED灯的型号:WS2812
        .color_component_format = LED_STRIP_COLOR_COMPONENT_FMT_RGB, // 三色素格式:RGB
        .flags = {
            .invert_out = false, // 数字信号是否反转,不需要反转
        }};

    // RMT外设配置
    led_strip_rmt_config_t rmt_config = {
        .clk_src = RMT_CLK_SRC_DEFAULT,                          // RMT红外外设工作频率
        .resolution_hz = LED_STRIP_RMT_RES_HZ,                   // RMT控制P2引脚反转频率:10M
        .mem_block_symbols = LED_STRIP_MEMORY_BLOCK_WORDS,       // RMT外设没有需要内存
        .flags = {
            .with_dma = LED_STRIP_USE_DMA, // 没有DMA
        }};

    // 初始化LED灯带组件
    led_strip_new_rmt_device(&strip_config, &rmt_config, &led_strip);
}

