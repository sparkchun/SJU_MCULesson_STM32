/**
	@Function:外设功能实现测试
**/

/**
	@Function:外设功能实现测试
**/
#include "PeriphTest.h"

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

