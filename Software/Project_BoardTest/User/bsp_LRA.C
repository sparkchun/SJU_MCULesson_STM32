/**
  ******************************************************************************
  * @file    bsp_lra.c
  * @author  cc
  * @version V1.0
  * @date    2024-09-01
  * @brief   LRA线性马达应用函数接口
  ******************************************************************************
  * @attention
  *
  * 实验平台:EKB_SJU_STM32 学习板 
  * 论坛     
  * 淘宝    : 
  *
  ******************************************************************************
  */
  
#include "bsp_lra.h"   

 /**
  * @brief  初始化控制LRA的IO
  * @param  无
  * @retval 无
  */
void LRA_GPIO_Config(void)
{		
	
		/*定义一个GPIO_InitTypeDef类型的结构体*/
		GPIO_InitTypeDef GPIO_InitStructure;
	
	//打开GPIO口时钟和总线复用功能时钟，先打开复用才能修改是否停用复用功能
		RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB | RCC_APB2Periph_AFIO,ENABLE);
	
		//关闭JTAG，使能SWD
		GPIO_PinRemapConfig(GPIO_Remap_SWJ_JTAGDisable,ENABLE);
	
		/*开启LED相关的GPIO外设时钟*/
		RCC_APB2PeriphClockCmd( LRA_GPIO_CLK, ENABLE);
	
		/*选择要控制的GPIO引脚*/
		GPIO_InitStructure.GPIO_Pin = LRA_GPIO_PIN;	

		/*设置引脚模式为通用推挽输出*/
		GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;   

		/*设置引脚速率为50MHz */   
		GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz; 

		/*调用库函数，初始化GPIO*/
		GPIO_Init(LRA_GPIO_PORT, &GPIO_InitStructure);	
		
		/*关掉外设*/
		LRA_OFF;
	
}

void Delay_lra(__IO uint32_t nCount)	 //简单的延时函数
{
	for(; nCount != 0; nCount--);
}

void LRA_Work(void)
{
	  LRA_ON;
		Delay_lra(0x06FFFF);//30ms
		LRA_OFF;
  // 	Delay_lra(0x02FFFF);
}



/*********************************************END OF FILE**********************/
