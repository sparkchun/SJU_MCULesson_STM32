/**
  ******************************************************************************
  * 202412《单片机原理及应用》综合实践考试
  ******************************************************************************
**/
#include "bsp_led.h"

 /**
  * @brief  初始化控制LED的IO
  * @param  无
  * @retval 无
  */
void LED_GPIO_Config(void)
{		
		/*定义一个GPIO_InitTypeDef类型的结构体*/
		GPIO_InitTypeDef GPIO_InitStructure;
	
		/*开启LED相关的GPIO外设时钟*/
		RCC_APB2PeriphClockCmd( LED4_GPIO_CLK|LED5_GPIO_CLK| LED6_GPIO_CLK|LED7_GPIO_CLK, ENABLE);
	
/*LED4-6端口初始化*/		
		/*选择要控制的GPIO引脚*/
		GPIO_InitStructure.GPIO_Pin = LED4_GPIO_PIN|LED5_GPIO_PIN|LED6_GPIO_PIN;	

		/*设置引脚模式为通用推挽输出*/
		GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;   

		/*设置引脚速率为50MHz */   
		GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz; 
	
		/*调用库函数，初始化GPIO*/
		GPIO_Init(LED4_GPIO_PORT, &GPIO_InitStructure);	 
	
/*LED7端口初始化*/		
		/*选择要控制的GPIO引脚*/
		GPIO_InitStructure.GPIO_Pin = LED7_GPIO_PIN;	

		/*设置引脚模式为通用推挽输出*/
		GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;   

		/*设置引脚速率为50MHz */   
		GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz; 
	
		/*调用库函数，初始化GPIO*/
		GPIO_Init(LED7_GPIO_PORT, &GPIO_InitStructure);	 
    
		/*设定单片机上电初始化后LED的初始工作状态--LED4-LED5灭，LED6-LED7亮 */
    LED_InitState();
}

 /**
  * @brief  初始化控制LED全灭
  * @param  无
  * @retval 无
  */
void LED_InitState(void)
{
		LED4_OFF;
		LED5_OFF;
		LED6_ON;
		LED7_ON;
}
 /**
  * @brief  初始化控制LED全灭
  * @param  无
  * @retval 无
  */
void LED_ALL_OFF(void)
{
		LED4_OFF;
		LED5_OFF;
		LED6_OFF;
		LED7_OFF;
}
void ControlLEDs(uint8_t ledCount)
{
    // 根据 ledCount 亮灭灯
    switch (ledCount)
    {
        case 0:
            LED7_OFF; // 灭 LED7
            LED6_OFF; // 灭 LED6
            LED5_OFF; // 灭 LED5
            LED4_OFF; // 灭 LED4
            break;
        case 1:
            LED7_ON;  // 亮 LED7
            LED6_OFF; // 灭 LED6
            LED5_OFF; // 灭 LED5
            LED4_OFF; // 灭 LED4
            break;
        case 2:
            LED7_ON;  // 亮 LED7
            LED6_ON;  // 亮 LED6
            LED5_OFF; // 灭 LED5
            LED4_OFF; // 灭 LED4
            break;
        case 3:
            LED7_ON;  // 亮 LED7
            LED6_ON;  // 亮 LED6
            LED5_ON;  // 亮 LED5
            LED4_OFF; // 灭 LED4
            break;
        case 4:
            LED7_ON;  // 亮 LED7
            LED6_ON;  // 亮 LED6
            LED5_ON;  // 亮 LED5
            LED4_ON;  // 亮 LED4
            break;
        default:
            // 超出范围，不做任何操作
            break;
    }
}
