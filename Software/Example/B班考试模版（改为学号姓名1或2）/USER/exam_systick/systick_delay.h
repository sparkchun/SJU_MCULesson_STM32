/**
  ******************************************************************************
  * 202412《单片机原理及应用》综合实践考试
  ******************************************************************************
**/
#ifndef _SYSTICK_DELAY_H
#define _SYSTICK_DELAY_H

#include "stm32f10x.h"
void Systick_config_HCLK(void);
void SysTickDelay_Nms(u32 Nms);
void SysTickDelay_Nus(u32 Nus);
 
#endif
