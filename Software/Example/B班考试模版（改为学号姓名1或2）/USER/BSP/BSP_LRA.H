/**
  ******************************************************************************
  * 202412《单片机原理及应用》综合实践考试
  ******************************************************************************
**/
#ifndef _BSP_LRA_H
#define _BSP_LRA_H

#include "stm32f10x.h"

#define LRA_GPIO_PORT    GPIOB			              /* GPIO端口 */
#define LRA_GPIO_CLK 	    RCC_APB2Periph_GPIOB		/* GPIO时钟 */
#define LRA_GPIO_PIN		  GPIO_Pin_3			        /* GPIO引脚编号 */



//控制线性马达振动的宏定义函数
#define LRA_OFF   GPIO_ResetBits(LRA_GPIO_PORT,LRA_GPIO_PIN)  //不振动
#define LRA_ON   GPIO_SetBits(LRA_GPIO_PORT,LRA_GPIO_PIN)     //振动



void LRA_GPIO_Config(void);


#endif
