#ifndef __INT_WS2812_H__
#define __INT_WS2812_H__
#include "led_strip.h"
#include "driver/gpio.h"
#include "Int_SC12B.h"
//控制灯带的GPIO引脚
#define LED_STRIP_GPIO_PIN 6
//灯带彩色灯的数量
#define LED_STRIP_LED_COUNT 12
//RMT外设操作P6引脚反转速度10M
#define LED_STRIP_RMT_RES_HZ (10 * 1000 * 1000)
//RMT不需要内存
#define LED_STRIP_MEMORY_BLOCK_WORDS 0
//没有使用DMA
#define LED_STRIP_USE_DMA 0

//三色素数组对外暴漏
extern uint8_t black[3] ;
extern uint8_t white[3] ;
extern uint8_t red[3]   ;
extern uint8_t green[3] ;
extern uint8_t blue[3]  ;
extern uint8_t cyan[3]  ;
extern uint8_t purple[3];


//1.WS2812初始化方法
void Int_WS2812_Init(void);

//2.关闭灯带上全部LED
void Int_WS2812_AllOff(void);

//3.点亮灯带上的某一个灯
void Int_WS2812_LightOne(KEY_NUMBER_T key_number, uint8_t colors[3]);
#endif
