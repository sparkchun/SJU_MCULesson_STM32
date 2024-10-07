/**
  ******************************************************************************
  * @file    bsp_led.c
  * @author  SparkStudio
  * @version V1.0
  * @date    2024-09-xx
  * @brief   Led应用函数接口
  ******************************************************************************
  * @attention
  *
  * 实验平台:SJU_EKB STM32 学习板 
  * 论坛    :
  * 淘宝    : 
  *
  ******************************************************************************
  */
  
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
		RCC_APB2PeriphClockCmd( LED4_6_GPIO_CLK|LED7_GPIO_CLK, ENABLE);
	
/*LED4-6端口初始化*/		
		/*选择要控制的GPIO引脚*/
		GPIO_InitStructure.GPIO_Pin = LED4_GPIO_PIN|LED5_GPIO_PIN|LED6_GPIO_PIN;	

		/*设置引脚模式为通用推挽输出*/
		GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;   

		/*设置引脚速率为50MHz */   
		GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz; 
	
		/*调用库函数，初始化GPIO*/
		GPIO_Init(LED4_6_GPIO_PORT, &GPIO_InitStructure);	 
	
/*LED7端口初始化*/				

			/*选择要控制的GPIO引脚*/
		GPIO_InitStructure.GPIO_Pin = LED7_GPIO_PIN;	

		/*设置引脚模式为通用推挽输出*/
		GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;   

		/*设置引脚速率为50MHz */   
		GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz; 
	
		/*调用库函数，初始化GPIO*/
		GPIO_Init(LED7_GPIO_PORT, &GPIO_InitStructure);		
		
		/*初始化后LED不工作*/
		LED_OFF();
}

/*
   brief:LED全灭
*/
void LED_OFF(void)
{
		LED4_OFF;
		LED5_OFF; 
		LED6_OFF;
		LED7_OFF;
}


 
 



/*********************************************END OF FILE**********************/
