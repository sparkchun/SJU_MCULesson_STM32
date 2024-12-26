/**
  ******************************************************************************
  * 202412《单片机原理及应用》综合实践考试
  ******************************************************************************
**/
#ifndef _BSP_TIM_H
#define _BSP_TIM_H

#include "stm32f10x.h"

#define 	BASIC_TIM 									TIM2 //宏定义使用的定时器
#define 	BASIC_TIM_APBxClock_FUN     RCC_APB1PeriphClockCmd  //使能定时时钟
#define 	BASIC_TIM_CLK 							RCC_APB1Periph_TIM2 //时钟
#define   BASIC_TIM_Prescaler         72-1   //定义总线时钟分频系数，进入定时器的时钟为：72MHz/72=1M,时钟周期=1微秒
#define 	BASIC_TIM_Period   					(1000-1)  //计数脉冲周期。由于要1ms中断，1ms=1us*1000 ，所以需要1000个脉冲
#define   BASIC_TIM_IRQ								TIM2_IRQn //定义中断源

void Tim_Config_NVIC_Init(void);
#endif

