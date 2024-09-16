#ifndef __SYSTICKDELAY_H
#define __SYSTICKDELAY_H       
//#include "stm32f10x_lib.h"
#include "stm32f10x.h"


void Systick_Delay(void);
void Delay_Nms(u16 Nms);
void Delay_Nus(u32 Nus);

#endif  /*SYSTICKDELAY_H*/


