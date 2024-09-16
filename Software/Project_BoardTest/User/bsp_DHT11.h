#ifndef __BSP_DHT_H
#define	__BSP_DHT_H


#include "stm32f10x.h"

/* 定义DHT连接的GPIO端口, 用户只需要修改下面的代码即可改变控制的LED引脚 */
/*学习板中连接至PA15，具有JTAG功能，初始化时需要屏蔽JTAG功能，开启普通IO工作*/

#define DHT11_GPIO_PORT    	GPIOA			              /* GPIO端口 */
#define DHT11_GPIO_CLK 	    RCC_APB2Periph_GPIOA		/* GPIO时钟 */
#define DHT11_GPIO_PIN		  GPIO_Pin_11			        /* GPIO引脚 */

typedef struct {
	  unsigned char recdata[4];
		unsigned char sum;
		unsigned char check;
    float temperature;  // 温度值
    float humidity;     // 湿度值
} DHT11_Data;

void DHT11_GPIO_Config(void);
void DHT11_delay(unsigned int delay_num);
void GPIO_Set_Pin_Output(void);
void GPIO_Set_Pin_Input(void);
DHT11_Data DHT11_Read(void);

#endif /* __BSP_DHT_H */
