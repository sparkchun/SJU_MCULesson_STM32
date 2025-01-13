#ifndef _SYSTICK_H_
#define _SYSTICK_H_

#include "stm32f10x.h"
void SysTick_Delay_ms(uint32_t Nms);
void SysTick_Delay_us(uint32_t Nus);
void SysTick_Init(void);
uint32_t SysTick_GetValue(void);

#endif
