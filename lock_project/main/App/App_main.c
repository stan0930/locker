#include "App_main.h"

void App_main_Init(void){
    Int_BDR6120_Init();
    Int_WTN6170_Init();
    Int_SC12B_Init();
    Int_WS2812_Init();
    Dri_NVS_Init();
}
