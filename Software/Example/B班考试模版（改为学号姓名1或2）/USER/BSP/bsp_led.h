/**
  ******************************************************************************
  * 202412《单片机原理及应用》综合实践考试
  ******************************************************************************
**/
#ifndef _BSP_LED_H
#define _BSP_LED_H

#include "stm32f10x.h"

#define LED4_GPIO_PORT    GPIOC			              /* GPIO端口 */
#define LED4_GPIO_CLK 	  RCC_APB2Periph_GPIOC		/* GPIO时钟 */
#define LED4_GPIO_PIN		  GPIO_Pin_13			        /* GPIO引脚编号 */

#define LED5_GPIO_PORT    GPIOC			              /* GPIO端口 */
#define LED5_GPIO_CLK 	  RCC_APB2Periph_GPIOC		/* GPIO时钟 */
#define LED5_GPIO_PIN		  GPIO_Pin_14			        /* GPIO引脚编号 */

#define LED6_GPIO_PORT    GPIOC			              /* GPIO端口 */
#define LED6_GPIO_CLK 	  RCC_APB2Periph_GPIOC		/* GPIO时钟 */
#define LED6_GPIO_PIN		  GPIO_Pin_15			        /* GPIO引脚编号 */

#define LED7_GPIO_PORT    GPIOB			              /* GPIO端口 */
#define LED7_GPIO_CLK 	  RCC_APB2Periph_GPIOB		/* GPIO时钟 */
#define LED7_GPIO_PIN		  GPIO_Pin_7			        /* GPIO引脚编号 */

//控制LED亮灭的宏定义函数
#define LED4_ON   GPIO_ResetBits(LED4_GPIO_PORT,LED4_GPIO_PIN)
#define LED4_OFF  GPIO_SetBits(LED4_GPIO_PORT,LED4_GPIO_PIN)

#define LED5_ON   GPIO_ResetBits(LED5_GPIO_PORT,LED5_GPIO_PIN)
#define LED5_OFF  GPIO_SetBits(LED5_GPIO_PORT,LED5_GPIO_PIN)

#define LED6_ON   GPIO_ResetBits(LED6_GPIO_PORT,LED6_GPIO_PIN)
#define LED6_OFF  GPIO_SetBits(LED6_GPIO_PORT,LED6_GPIO_PIN)

#define LED7_ON   GPIO_ResetBits(LED7_GPIO_PORT,LED7_GPIO_PIN)
#define LED7_OFF  GPIO_SetBits(LED7_GPIO_PORT,LED7_GPIO_PIN)

void LED_GPIO_Config(void);
void LED_InitState(void);
void LED_ALL_OFF(void);
void ControlLEDs(uint8_t ledCount);
#endif
