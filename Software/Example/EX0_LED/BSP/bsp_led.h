#ifndef _BSP_LED_H
#define	_BSP_LED_H


#include "stm32f10x.h"

/* 定义LED2连接的GPIO端口, 用户只需要修改下面的代码即可改变控制的LED引脚 */

#define LED4_6_GPIO_PORT    GPIOC			              /* GPIO端口 */
#define LED4_6_GPIO_CLK 	  RCC_APB2Periph_GPIOC		/* GPIO时钟 */

#define LED4_GPIO_PIN		    GPIO_Pin_13			        /* GPIO引脚 */
#define LED5_GPIO_PIN		    GPIO_Pin_14			        /* GPIO引脚 */
#define LED6_GPIO_PIN		    GPIO_Pin_15			        /* GPIO引脚 */

#define LED7_GPIO_PORT    	GPIOB			              /* GPIO端口 */
#define LED7_GPIO_CLK 	    RCC_APB2Periph_GPIOB		/* GPIO时钟 */
#define LED7_GPIO_PIN		    GPIO_Pin_7		 	        /* GPIO引脚 */

#define LED4_OFF GPIO_SetBits(LED4_6_GPIO_PORT,LED4_GPIO_PIN)  // 灭
#define LED4_ON GPIO_ResetBits(LED4_6_GPIO_PORT,LED4_GPIO_PIN)  // 亮

#define LED5_OFF GPIO_SetBits(LED4_6_GPIO_PORT,LED5_GPIO_PIN)  // 灭
#define LED5_ON GPIO_ResetBits(LED4_6_GPIO_PORT,LED5_GPIO_PIN)  // 亮

#define LED6_OFF GPIO_SetBits(LED4_6_GPIO_PORT,LED6_GPIO_PIN)  // 灭
#define LED6_ON GPIO_ResetBits(LED4_6_GPIO_PORT,LED6_GPIO_PIN)  // 亮

#define LED7_OFF GPIO_SetBits(LED7_GPIO_PORT,LED7_GPIO_PIN)  // 灭
#define LED7_ON GPIO_ResetBits(LED7_GPIO_PORT,LED7_GPIO_PIN)  // 亮

void LED_GPIO_Config(void);
void LED_OFF(void);

#endif /* __LED_H */
