#ifndef __BSP_BUZZER_H
#define	__BSP_BUZZER_H


#include "stm32f10x.h"

/* 定义Buzzer连接的GPIO端口, 用户只需要修改下面的代码即可改变控制的LED引脚 */

#define Buzzer_GPIO_PORT    GPIOA			              /* GPIO端口 */
#define Buzzer_GPIO_CLK 	  RCC_APB2Periph_GPIOA		/* GPIO时钟 */
#define Buzzer_GPIO_PIN		  GPIO_Pin_1			        /* GPIO引脚 */

 
#define Buzzer_ON  GPIO_SetBits(Buzzer_GPIO_PORT,Buzzer_GPIO_PIN);  // 响
#define Buzzer_OFF GPIO_ResetBits(Buzzer_GPIO_PORT,Buzzer_GPIO_PIN);  // 静

void Buzzer_GPIO_Config(void);

#endif /* __BSP_BUZZER_H */
