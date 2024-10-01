#ifndef _bsp_Seg7_HC595_H
#define	_bsp_Seg7_HC595_H

#include "stm32f10x.h"

/* 定义74hc595连接的GPIO端口, 用户只需要修改下面的代码即可改变控制的LRA引脚 */
#define  HC595_GPIO_PORT    	  GPIOB			              /* GPIO端口 */
#define  HC595_GPIO_RCC_CLK 	  RCC_APB2Periph_GPIOB		/* GPIO时钟 */
#define  HC595_DATA_GPIO_PIN		GPIO_Pin_13			        /* hc595数据输入GPIO引脚 */ //
#define  HC595_SH_GPIO_PIN		  GPIO_Pin_15			        /* hc595 数据内部移位GPIO引脚 */ //
#define  HC595_ST_GPIO_PIN		  GPIO_Pin_14			        /* hc595 数据存储输出GPIO引脚 */ //
 
#define HC595_DATA_L   GPIO_ResetBits(HC595_GPIO_PORT,HC595_DATA_GPIO_PIN)    
#define HC595_DATA_H   GPIO_SetBits(HC595_GPIO_PORT,HC595_DATA_GPIO_PIN)    

#define HC595_SHCLK_L   GPIO_ResetBits(HC595_GPIO_PORT,HC595_SH_GPIO_PIN)   
#define HC595_SHCLK_H   GPIO_SetBits(HC595_GPIO_PORT,HC595_SH_GPIO_PIN)    

#define HC595_STCLK_L   GPIO_ResetBits(HC595_GPIO_PORT,HC595_ST_GPIO_PIN)   
#define HC595_STCLK_H   GPIO_SetBits(HC595_GPIO_PORT,HC595_ST_GPIO_PIN)  

void Delay_595(__IO uint32_t nCount);
void Seg7_GPIO_Config(void); 						/*端口初始化*/
uint8_t GetChar_Index(uint8_t sdat);		/*获取字符对应的字库下标*/ 
uint8_t SendChar_Seg7(uint8_t sdat);		/*调用输出相应字符*/
void SendCode_595(uint8_t sdat);				/*底层驱动，输出通过595输出*/
void SendString_Seg7(char *str,uint16_t interval);				/*数码管间隔显示字符*/

#endif /* _Seg7_HC595_h */
