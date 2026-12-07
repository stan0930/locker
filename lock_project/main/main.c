#include <stdio.h>
#include "Int_BDR6120.h"
#include "Int_WTN6170.h"
void app_main(void)
{
    Int_WTN6170_Init();
    Int_WTN6170_SendByte(0xF3);//连码
    Int_WTN6170_SendByte(93);//卡片已注册
    Int_WTN6170_SendByte(0xF3);
    Int_WTN6170_SendByte(11);//水滴音效
    Int_WTN6170_SendByte(0xF3);
    Int_WTN6170_SendByte(14);//门铃音效
}