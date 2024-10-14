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

void KEY_GPIO_Config(void);
uint8_t KeyScan(void);

#endif
