/**
  ******************************************************************************
  * 202412《单片机原理及应用》综合实践考试
  ******************************************************************************
**/
#ifndef _SYSTICK_H_
#define _SYSTICK_H_

#include "stm32f10x.h"
void SysTick_Delay_ms(uint32_t Nms);
void SysTick_Delay_us(uint32_t Nus);
#endif
