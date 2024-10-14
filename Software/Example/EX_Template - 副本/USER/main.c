
/**
  ******************************************************************************
  * @file    main.c
  * @author  SparkStudio
  * @version V1.0
  * @date    2024-09-xx
  * @brief    
  ******************************************************************************
  * @attention
  *
  * 实验平台:SJU_EKB STM32 学习板 
  * 论坛    :
  * 淘宝    : 
  *
  ******************************************************************************
  */	
#include "main.h"	




static void NVIC_Configuration(void)
{
	NVIC_InitTypeDef  NVIC_InitStructure;
	
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_1);
	
	NVIC_InitStructure.NVIC_IRQChannel=KEY1_INT_EXIT_IRQ;
	
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority=1;
	
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1;
	
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
	
	NVIC_Init(&NVIC_InitStructure);	
	//KEY2的中断配置和KEY1类似，差别在KEY2所在
	NVIC_InitStructure.NVIC_IRQChannel=KEY2_INT_EXIT_IRQ;
	NVIC_Init(&NVIC_InitStructure);	
}
/**
  * @brief  硬件初始化函数
  * @param  None
  * @retval int
**/
void HW_Init(void)
{
	  NVIC_Configuration();//配置中断控制器
	
		LED_GPIO_Config();   //LED灯初始化
		BUZZER_GPIO_Config();//蜂鸣器初始化
		KEY_GPIO_Config();   //按键端口初始化
		KEY_EXTI_GPIO_Config(); //按键中断初始化
	  LRA_GPIO_Config(); 	//LRA端口初始化
	  H595_GPIO_Config();
}
/**
  * @brief  main函数
  * @param  None
  * @retval int
**/
int main(void)
{
	HW_Init();//硬件初始化	
	Seg7_Test();
	while(1)
	{		
		{
			if(KEY2_Pressed)
			{
				if(--Seg7_num<0)Seg7_num=9;
				SendTo_595(Seg7_num);	
				KEY  2_Pressed=0;
			}
			if(KEY1_Pressed)
			{
				if(++Seg7_num>9)Seg7_num=0;
				SendTo_595(Seg7_num);
				KEY1_Pressed=0;
			}
		}
	
		// Loop_Task();//循环任务、
		//Loop_Task_KEY();
	}
}

