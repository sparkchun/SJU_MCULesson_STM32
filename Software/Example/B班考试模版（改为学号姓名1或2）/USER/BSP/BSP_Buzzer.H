/**
  ******************************************************************************
  * 202412《单片机原理及应用》综合实践考试
  ******************************************************************************
**/
#ifndef _BSP_BUZZER_H
#define _BSP_BUZZER_H

#include "stm32f10x.h"

#define BUZZER_GPIO_PORT    GPIOA			              /* GPIO端口 */
#define BUZZER_GPIO_CLK 	  RCC_APB2Periph_GPIOA		/* GPIO时钟 */
#define BUZZER_GPIO_PIN		  GPIO_Pin_1			        /* GPIO引脚编号 */



//控制蜂鸣器0/1工作的宏定义函数
#define BUZZER_OFF   GPIO_ResetBits(BUZZER_GPIO_PORT,BUZZER_GPIO_PIN)
#define BUZZER_ON    GPIO_SetBits(BUZZER_GPIO_PORT,BUZZER_GPIO_PIN)



void BUZZER_GPIO_Config(void);


#endif
