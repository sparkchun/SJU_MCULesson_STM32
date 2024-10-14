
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
#include "PeriphTest.h"



/**
  * @brief  硬件初始化函数
  * @param  None
  * @retval int
**/
void HW_Init(void)
{
		LED_GPIO_Config();   //LED灯初始化
		BUZZER_GPIO_Config();//蜂鸣器初始化
		KEY_GPIO_Config();	//按键初始化
		LRA_GPIO_Config(); 	//Init LRA I/O
		H595_GPIO_Config();// Init SEG7 I/O
}
/**
  * @brief  main函数
  * @param  None
  * @retval int
**/
int main(void)
{
	HW_Init();//硬件初始化
	Seg7_Test();//数码管显示
	while(1)
	{	
		//Loop_Task();//循环任务、
		Loop_Task_KEY();//循环检测按键动作并执行按键任务
	}
}

