#ifndef _SYSTICK_H
#define _SYSTICK_H

#include "stm32f10x.h"
void Delay_ms_SysTick(uint32_t Nms);
void Delay_us_SysTick(uint32_t Nus);
void SysTick_Int_1msConfig(void);
#endif
