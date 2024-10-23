#ifndef __SYSTICK_H__
#define __SYSTICK_H__

#include "stm32f10x.h" 


void Systick_Delay(void);
void Delay_Nms(uint16_t Nms);
void Delay_Nus(uint32_t Nus);
#endif