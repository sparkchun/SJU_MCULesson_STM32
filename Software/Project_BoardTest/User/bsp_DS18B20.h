#ifndef __BSP_DS18B20_H
#define	__BSP_DS18B20_H


#include "stm32f10x.h"

/* 定义DHT连接的GPIO端口, 用户只需要修改下面的代码即可改变控制的LED引脚 */
/*学习板中连接至PA15，具有JTAG功能，初始化时需要屏蔽JTAG功能，开启普通IO工作*/

#define DS18B20_PORT    	    GPIOA			              /* GPIO端口 */
#define DS18B20_GPIO_PORT    	GPIOA			              /* GPIO端口 */

#define DS18B20_GPIO_CLK 	    RCC_APB2Periph_GPIOA		/* GPIO时钟 */
#define DS18B20_GPIO_PIN		  GPIO_Pin_11			        /* GPIO引脚 */

#define Get_DQ GPIO_ReadInputDataBit(DS18B20_GPIO_PORT, DS18B20_GPIO_PIN)

 
typedef struct {
	  unsigned char recdata[4];
		unsigned char sum;
		unsigned char check;
    float temperature;  // 温度值
    float humidity;     // 湿度值
} DS18B20_Data;

void DS18B20_GPIO_Config(void);
void DS18B20_delay(unsigned int delay_num);
void DS18B20GPIO_Set_Pin_Input(void);
void DS18B20GPIO_Set_Pin_Output(void);
static void DS18B20_Write_Bit(uint8_t wbit);
void DS18B20_Write_Byte(uint8_t wByte);
static uint8_t DS18B20_Read_Bit(void);
static uint8_t DS18B20_Read_Byte(void);
float DS18B20_ReadTemperature(void);
uint8_t DS18B20_Check_Response(void);


#endif /* __BSP_DHT_H */
