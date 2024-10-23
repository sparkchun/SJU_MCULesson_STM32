#ifndef _SYSTICK_DELAY_H
#define _SYSTICK_DELAY_H

#include "stm32f10x.h"
void Systick_Delay(void);
void Delay_Nms(u16 Nms);
void Delay_Nus(u32 Nus);

#endif
