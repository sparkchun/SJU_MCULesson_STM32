#ifndef __KEY_H
#define	__KEY_H


#include "stm32f10x.h"

/* 定义KEY连接的GPIO端口, 用户只需要修改下面的代码即可改变控制的LED引脚 */

#define KEY1_GPIO_PORT    GPIOB			              /* GPIO端口 */
#define KEY1_GPIO_CLK 	  RCC_APB2Periph_GPIOB		/* GPIO时钟 */
#define KEY1_GPIO_PIN		  GPIO_Pin_1			        /* GPIO引脚 */

#define KEY2_GPIO_PORT    GPIOA			              /* GPIO端口 */
#define KEY2_GPIO_CLK 	  RCC_APB2Periph_GPIOA		/* GPIO时钟 */
#define KEY2_GPIO_PIN		  GPIO_Pin_4			        /* GPIO引脚 */

#define KEY_Encoder_GPIO_PORT    GPIOB			              /* GPIO端口 */
#define KEY_Encoder_GPIO_CLK 	   RCC_APB2Periph_GPIOB		/* GPIO时钟 */
#define KEY_Encoder_GPIO_PIN		  GPIO_Pin_12			        /* GPIO引脚 */

void KEY_GPIO_Config(void);

#endif /* __KEY_H */
