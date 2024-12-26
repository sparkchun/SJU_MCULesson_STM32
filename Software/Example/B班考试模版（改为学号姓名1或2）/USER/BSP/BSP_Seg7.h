/**
  ******************************************************************************
  * 202412《单片机原理及应用》综合实践考试
  ******************************************************************************
**/
#ifndef _BSP_SEG7_H
#define _BSP_SEG7_H

#include "stm32f10x.h"
//PB13~PB15
#define H595_GPIO_PORT    GPIOB		              /* GPIO端口 */
#define H595_GPIO_CLK 	  RCC_APB2Periph_GPIOB		/* GPIO时钟 */


#define H595_SDAT_GPIO_PIN		  GPIO_Pin_13			  /* 串行输入数据 GPIO引脚编号 */
#define H595_STCP_GPIO_PIN		  GPIO_Pin_14			  /* Storage锁存输出 引脚编号 */
#define H595_SHCP_GPIO_PIN		  GPIO_Pin_15			  /* Shift内部移位始终 引脚编号 */



//控制数据、始终引脚高低\电平的宏定义函数
#define H595_SDAT_L   GPIO_ResetBits(H595_GPIO_PORT,H595_SDAT_GPIO_PIN)
#define H595_SDAT_H   GPIO_SetBits(H595_GPIO_PORT,H595_SDAT_GPIO_PIN)

#define H595_STCP_L   GPIO_ResetBits(H595_GPIO_PORT,H595_STCP_GPIO_PIN)
#define H595_STCP_H   GPIO_SetBits(H595_GPIO_PORT,H595_STCP_GPIO_PIN)

#define H595_SHCP_L   GPIO_ResetBits(H595_GPIO_PORT,H595_SHCP_GPIO_PIN)
#define H595_SHCP_H   GPIO_SetBits(H595_GPIO_PORT,H595_SHCP_GPIO_PIN)

void H595_GPIO_Config(void);
void SendTo_595(uint8_t sdat);

#endif
