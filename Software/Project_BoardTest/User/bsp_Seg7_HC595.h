#ifndef _bsp_Seg7_HC595_H
#define	_bsp_Seg7_HC595_H


#include "stm32f10x.h"

/* 定义线性马达连接的GPIO端口, 用户只需要修改下面的代码即可改变控制的LRA引脚 */
/*注意：PB3硬件上电复位默认复用为JTAG功能，需要在IO初始化中关掉该功能*/
#define HC595_GPIO_PORT    	GPIOB			              /* GPIO端口 */
#define HC595_GPIO_RCC_CLK 	    RCC_APB2Periph_GPIOB		/* GPIO时钟 */
#define  HC595_DATA_GPIO_PIN		GPIO_Pin_13			        /* hc595数据输入GPIO引脚 */ //
#define  HC595_SH_GPIO_PIN		  GPIO_Pin_15			        /* hc595 数据移位GPIO引脚 */ //
#define  HC595_ST_GPIO_PIN		  GPIO_Pin_14			        /* hc595 数据存储输出GPIO引脚 */ //
 
#define HC595_DATA_L   GPIO_ResetBits(HC595_GPIO_PORT,HC595_DATA_GPIO_PIN)    
#define HC595_DATA_H   GPIO_SetBits(HC595_GPIO_PORT,HC595_DATA_GPIO_PIN)    

#define HC595_SHCLK_L   GPIO_ResetBits(HC595_GPIO_PORT,HC595_SH_GPIO_PIN)   
#define HC595_SHCLK_H   GPIO_SetBits(HC595_GPIO_PORT,HC595_SH_GPIO_PIN)    

#define HC595_STCLK_L   GPIO_ResetBits(HC595_GPIO_PORT,HC595_ST_GPIO_PIN)   
#define HC595_STCLK_H   GPIO_SetBits(HC595_GPIO_PORT,HC595_ST_GPIO_PIN)  

void Seg7_GPIO_Config(void);
void Seg7Module_SendByte(unsigned char Odat);
#endif /* _Seg7_HC595_h */
