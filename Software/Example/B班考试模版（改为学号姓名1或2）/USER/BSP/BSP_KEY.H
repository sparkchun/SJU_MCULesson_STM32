/**
  ******************************************************************************
  * 202412《单片机原理及应用》综合实践考试
  ******************************************************************************
**/
#ifndef _BSP_KEY_H
#define _BSP_KEY_H

#include "stm32f10x.h"

#define KEY1_GPIO_PORT    GPIOB			              /* GPIO端口 */
#define KEY1_GPIO_CLK 	  RCC_APB2Periph_GPIOB		/* GPIO时钟 */
#define KEY1_GPIO_PIN		  GPIO_Pin_1			        /* GPIO引脚编号 */

#define KEY2_GPIO_PORT    GPIOA			              /* GPIO端口 */
#define KEY2_GPIO_CLK 	  RCC_APB2Periph_GPIOA		/* GPIO时钟 */
#define KEY2_GPIO_PIN		  GPIO_Pin_4			        /* GPIO引脚编号 */

//控制蜂鸣器0/1工作的宏定义函数
#define Read_Key1   GPIO_ReadInputDataBit(KEY1_GPIO_PORT,KEY1_GPIO_PIN)
#define Read_Key2   GPIO_ReadInputDataBit(KEY2_GPIO_PORT,KEY2_GPIO_PIN)

//开启PB1引脚外部输入中断，需要
/*
  打开AFIO时钟：AFIO是引脚功能服用的寄存器 ，PB1设置为输入后，需要打开中断功能
	寄存器
*/
#define GPIO_AFIO_CLK 	  RCC_APB2Periph_AFIO		/* GPIO复用功能时钟 */
/*KEY1*/
#define KEY1_INT_EXTI_PORTSOURCE  GPIO_PortSourceGPIOB
#define KEY1_INT_EXTI_PINSOURCE   GPIO_PinSource1
#define KEY1_INT_EXTI_LINE        EXTI_Line1
#define KEY1_INT_EXTI_IRQ         EXTI1_IRQn

/*KEY2*/
#define KEY2_INT_EXTI_PORTSOURCE  GPIO_PortSourceGPIOA
#define KEY2_INT_EXTI_PINSOURCE   GPIO_PinSource4
#define KEY2_INT_EXTI_LINE        EXTI_Line4
#define KEY2_INT_EXTI_IRQ         EXTI4_IRQn
void KEY_GPIO_Config(void);
void KEY_INT_GPIO_Config(void);
uint8_t KeyScan(void);

#endif
