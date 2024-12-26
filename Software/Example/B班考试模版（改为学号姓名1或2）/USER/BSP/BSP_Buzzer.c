/**
  ******************************************************************************
  * 202412《单片机原理及应用》综合实践考试
  ******************************************************************************
**/
#include "bsp_buzzer.h"

 /**
  * @brief  初始化控制Buzzer的IO
  * @param  无
  * @retval 无
  */
void BUZZER_GPIO_Config(void)
{		
		/*定义一个GPIO_InitTypeDef类型的结构体*/
		GPIO_InitTypeDef GPIO_InitStructure;
	
		/*开启蜂鸣器相关的GPIO外设时钟*/
		RCC_APB2PeriphClockCmd( BUZZER_GPIO_CLK, ENABLE);
	
/*蜂鸣器端口初始化*/		
		/*选择要控制的GPIO引脚*/
		GPIO_InitStructure.GPIO_Pin = BUZZER_GPIO_PIN;	

		/*设置引脚模式为通用推挽输出*/
		GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;   

		/*设置引脚速率为50MHz */   
		GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz; 
	
		/*调用库函数，初始化GPIO*/
		GPIO_Init(BUZZER_GPIO_PORT, &GPIO_InitStructure);	 
	

    
		/*设定单片机上电初始化后蜂鸣器的初始工作状态--不响*/
		BUZZER_OFF; 
  
}


