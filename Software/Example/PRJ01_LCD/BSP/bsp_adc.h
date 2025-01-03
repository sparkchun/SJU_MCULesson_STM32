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

// 定义常量
#define ADC_MAX_CodeValue 		4095.0f  // ADC 最大值
#define ADC_REF_Voltage			 	3.323f   // ADC 参考电压,根据实际情况修改
#define VOLTAGE_SCALE_FACTOR (ADC_REF_Voltage / ADC_MAX_CodeValue) // 预先计算比例系数

void ADCx_Init(void);
uint16_t Read_ADC_Value(void);



#endif

