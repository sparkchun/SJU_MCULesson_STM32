/**
  ******************************************************************************
  * 202412《单片机原理及应用》综合实践考试
  ******************************************************************************
**/

#ifndef _BSP_ADC_H_
#define _BSP_ADC_H_

#include "stm32f10x.h"

// ADC 编号选择
// 可以是 ADC1/2，本开发板用的ADC1_IN0通道，如果使用ADC1，中断相关的要改成ADC1的
#define    ADC_APBxClock_FUN             RCC_APB2PeriphClockCmd
#define    ADCx                          ADC1
#define    ADC_CLK                       RCC_APB2Periph_ADC1

// ADC GPIO宏定义
// 注意：用作ADC采集的IO必须没有复用，否则采集电压会有影响
#define    ADC_GPIO_APBxClock_FUN        RCC_APB2PeriphClockCmd
#define    ADC_GPIO_CLK                  RCC_APB2Periph_GPIOA  
#define    ADC_PORT                      GPIOA
#define    ADC_PIN                       GPIO_Pin_0
// ADC 通道宏定义
#define    ADC_CHANNEL                   ADC_Channel_0
// ADC 中断相关宏定义
#define    ADC_IRQ                       ADC1_2_IRQn
#define    ADC_IRQHandler                ADC1_2_IRQHandler

void ADCx_Init(void);
uint16_t Read_ADC_Value(void);



#endif

