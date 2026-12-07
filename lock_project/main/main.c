#include <stdio.h>
#include "Int_BDR6120.h"
void app_main(void)
{
    //初始化电机
    Int_BDR6120_Init();
    //开锁
    Int_BDR6120_OpenLock();
}
