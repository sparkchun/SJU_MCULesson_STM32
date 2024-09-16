#ifndef __bsp_lra_H
#define	__bsp_lra_H


#include "stm32f10x.h"

/* 定义线性马达连接的GPIO端口, 用户只需要修改下面的代码即可改变控制的LRA引脚 */
/*注意：PB3硬件上电复位默认复用为JTAG功能，需要在IO初始化中关掉该功能*/
#define LRA_GPIO_PORT    	GPIOB			              /* GPIO端口 */
#define LRA_GPIO_CLK 	    RCC_APB2Periph_GPIOB		/* GPIO时钟 */
#define LRA_GPIO_PIN		  GPIO_Pin_3			        /* GPIO引脚 */ //

#define LRA_OFF  GPIO_ResetBits(LRA_GPIO_PORT,LRA_GPIO_PIN)   /*低电平LRA不工作*/
#define LRA_ON   GPIO_SetBits(LRA_GPIO_PORT,LRA_GPIO_PIN)   /*低电平LRA不工作*/
void LRA_GPIO_Config(void);
void LRA_Work(void);
void Delay_lra(__IO uint32_t nCount);	 //简单的延时函数

#endif /* __LED_H */
