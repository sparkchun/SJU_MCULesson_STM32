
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
#include "stm32f10x.h" 
#include "stdio.h"
#include "bsp_led.h"
#include "bsp_buzzer.h"
#include "bsp_key.h"
#include "bsp_lra.h"
#include "bsp_seg7.h"
#include "systick.h"
#include "bsp_tim.h"
#include "bsp_uart.h"
#include "bsp_adc.h"

uint16_t systick_flag=0;

uint8_t Tim_1s_event_Flag=0; //1秒周期内事件标识。自己可以重新取名

/**
  * @brief  最大秒级延时函数
  * @param  nCount :延时数  
  * @retval None
**/
void Delay(__IO uint32_t nCount)	 //简单的延时函数
{
	for(; nCount != 0; nCount--);
}


/**
  * @brief  us级延时函数
  * @param  delay_num :延时数 （72M系统时钟，逻辑分析仪测量延时时间大约 =420ns+ (delay_num-1) * 130ns ）
  * @retval None
**/

void delayus(uint16_t delay_num)
{
	while(delay_num--);
}

void LED_Flash_Task1(void)
{
		LED4_OFF;
		LED5_ON;
		LED6_OFF;
		LED7_ON;
}
void LED_Flash_Task2(void)
{
		LED4_ON;
		LED5_OFF;
		LED6_ON;
		LED7_OFF;
}
/**
  * @brief  LED闪烁任务函数：LED4\LED6同步，LED5\LED7同步，
  * @param  None
  * @retval None
**/
void LED_Flash(void)
{
	LED_Flash_Task1();
	Delay(0xfffff);
	LED_Flash_Task2();
	Delay(0xfffff);
}
/**
  * @brief  蜂鸣器任务函数：响一声
  * @param  None
  * @retval None
**/
void Buzzer_beep(void)
{
	BUZZER_ON;
	Delay(0xfffff);Delay(0xfffff);
	BUZZER_OFF;
	Delay(0xfffff);
}
/**
  * @brief  while(1)中循环任务函数
  * @param  None
  * @retval int
**/
void Loop_Task(void)
{
		LED_Flash();//LED灯任务
		Buzzer_beep();//蜂鸣器任务
}
/**
* @brief  按键key1处理任务:控制蜂鸣器响滴一声
  * @param  None
  * @retval None
**/
void Key1_Task()
{
	Buzzer_beep();
}
/**
* @brief  按键key2处理任务:LED闪一下
  * @param  None
  * @retval None
**/
void Key2_Task()
{
	LED_Flash();
}

/**
* @brief  按键key1、2同时按下处理任务:LED闪一下、嘀一声
  * @param  None
  * @retval None
**/
void KeyB_Task()
{
		LED_Flash();//LED灯任务
		Buzzer_beep();//蜂鸣器任务
	
}

 /**
  * @brief  按键后马达振动反馈的处理任务
  * @param  None
  * @retval None
**/
void LRA_FOR_KEY(void)
{
	LRA_ON;Delay(0x8ffff);
	LRA_OFF;
}


/**
  * @brief  按键检测处理任务
  * @param  None
  * @retval None
**/
void Loop_Task_KEY(void)
{
	switch(KeyScan())
	{
		case 0x01:LRA_FOR_KEY();Key1_Task();
			break;
		case 0x02:LRA_FOR_KEY();Key2_Task();
			break;
		case 0x03:LRA_FOR_KEY();KeyB_Task();
			break;
		default:
			break;
	}
}
/**
  * @brief  LRA线性马达测试
  * @param  None
  * @retval int
**/
void LRA_Test(void)
{
	LRA_ON;Delay(0x8ffff); 
	LRA_OFF;Delay(0xfffff); 
}


/**
  * @brief  数码管显示测试：0-9显示
  * @param  None
  * @retval int
**/
void Seg7_Test(void)
{
	uint8_t i;
	for(i=0;i<10;i++)
	{
		SendTo_595(i);
		Delay(0xfffff);
	}	 
}

/**
  * @brief  systick  ms延时测试
  * @param  None
  * @retval int
**/
void LED_Flash_SystickMsDelay(void)
{
	LED4_ON;
	SysTick_Delay_us(1);
	LED4_OFF;
	SysTick_Delay_us(1);
}

/**
  * @brief  硬件初始化函数
  * @param  None
  * @retval int
**/
void HW_Init(void)
{
//		LED_GPIO_Config();   //LED灯初始化
//		BUZZER_GPIO_Config();//蜂鸣器初始化
//		KEY_GPIO_Config();	//按键初始化
//	  KEY_INT_GPIO_Config();
//		LRA_GPIO_Config(); 	//Init LRA I/O
//		H595_GPIO_Config();// Init SEG7 I/O
	  //Tim_Config_NVIC_Init(); //初始化定时器
		DebugUsart_Config();
		ADCx_Init();
}
/**
  * @brief  main函数
  * @param  None
  * @retval int
**/
int main(void)
{
	uint32_t adcValue ;
	char buffer[100];
	HW_Init();//硬件初始化
	Seg7_Test();//数码管显示	
	USART_SendString(Debug_USARTx,"this is my first hello !\n");
	printf(" \n");
	while(1)
	{   
		
		adcValue=Read_ADC_Value();
		
	 // 计算实际输入电压
		float voltage = (adcValue / 4095.0) * 3.323; // 计算电压值
		if(voltage > (3.3*0.9))	
		{
			ControlLEDs(4);
		}
		else 	if(voltage > (3.3*0.7))	
		{
			ControlLEDs(3);
		}
		else 	if(voltage > (3.3*0.4))	
		{
			ControlLEDs(2);
		}
		else 	if(voltage > (3.3*0.15))	
		{
			ControlLEDs(1);
		}
		else 	 
		{
			ControlLEDs(0);
		}
		// 直接使用 printf 输出
    printf("ADC Value: %lu, Voltage: %.3f V\r\n", adcValue, voltage);
			// 准备输出的字符串			
      //  sprintf(buffer, "ADC Value: %lu, Voltage: %.2f V\r\n", adcValue, voltage);  // 格式化字符串
		
		//USART_SendString(Debug_USARTx,"this is my first hello\n");
		 // printf(" \n");//USART_SendByte(Debug_USARTx,'b'); 
		
			SysTick_Delay_ms(200);
	//	
//			if(Tim_1s_event_Flag)BUZZER_ON;
//			else BUZZER_OFF;
	//	LED_Flash_SystickMsDelay();
	//Loop_Task();//循环任务
		//Loop_Task_KEY();//循环检测按键动作并执行按键任务
	}
}

