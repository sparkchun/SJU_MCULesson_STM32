
/**
  ******************************************************************************
  * @file    main.c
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
	
#include "stm32f10x.h"
#include "bsp_led.h"


void Delay(__IO uint32_t nCount)	 //简单的延时函数
{
	for(; nCount != 0; nCount--);
}

void delayus(uint16_t delay_num)
{
	while(delay_num--);
}

void LED_Test_Task1(void)
{
	LED4_OFF;
	LED5_ON; 
	LED6_OFF;
	LED7_ON;	
}
void LED_Test_Task2(void)
{
	LED5_OFF;
	LED4_ON; 
	LED7_OFF;
	LED6_ON;	
}
void LED_Test(void)
{
	LED_Test_Task1();Delay(0xfffff);
	LED_Test_Task2();Delay(0xfffff);
}

void Bsp_Init(void)
{
	LED_GPIO_Config();
}
int main(void)
{
	Bsp_Init();
	
	while(1)
	{
		LED_Test();
	}
}
