/**
  ******************************************************************************
  * @file    bsp_led.c
  * @author  fire
  * @version V1.0
  * @date    2013-xx-xx
  * @brief   led应用函数接口
  ******************************************************************************
  * @attention
  *
  * 实验平台:野火 F103-指南者 STM32 开发板 
  * 论坛    :http://www.firebbs.cn
  * 淘宝    :https://fire-stm32.taobao.com
  *
  ******************************************************************************
  */
  
#include "bsp_key.h"   

 /**
  * @brief  初始化控制LED的IO
  * @param  无
  * @retval 无
  */
void KEY_GPIO_Config(void)
{		
		/*定义一个GPIO_InitTypeDef类型的结构体*/
		GPIO_InitTypeDef GPIO_InitStructure;
	
		/*开启LED相关的GPIO外设时钟*/
		RCC_APB2PeriphClockCmd(KEY1_GPIO_CLK|KEY2_GPIO_CLK, ENABLE);
	
/*KEY1端口初始化*/		
		/*选择要控制的GPIO引脚*/
		GPIO_InitStructure.GPIO_Pin = KEY1_GPIO_PIN|KEY_Encoder_GPIO_PIN;	

		/*设置引脚模式为通用上拉输入*/
		GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;   

		/*设置引脚速率为50MHz */   
		GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz; 
	
		/*调用库函数，初始化GPIO*/
		GPIO_Init(KEY1_GPIO_PORT, &GPIO_InitStructure);	 
	
/*KEY2端口初始化*/				

			/*选择要控制的GPIO引脚*/
		GPIO_InitStructure.GPIO_Pin = KEY2_GPIO_PIN;	

		/*设置引脚模式为通用上拉输入*/
		GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;   

		/*设置引脚速率为50MHz */   
		GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz; 
	
		/*调用库函数，初始化GPIO*/
		GPIO_Init(KEY2_GPIO_PORT, &GPIO_InitStructure);		
}

 
/**
     功能：状态机法按键扫描，通过两个扫描周期确定按键是否按下
           如果识别按键动作 （电平由1->0），则认为有按键按下
     返回值：返回按键位置，0x01--key1 0x02--key2  0x03--key1和key2同时按下  0x04--key_encoder
**/
uint8_t  KEY_Scan(void)
{
		uint8_t key1_now,key2_now,key3_now;
		static uint8_t key1_old=0,key2_old=0,key3_old=0;
		uint8_t key_pressed=0;	
		key1_now=Read_Key1;
		if(key1_old==1 && key1_now==0) //按键识别  ，识别按键动作 （电平由1->0）
		{
			key_pressed=0x01;
		}		
		key1_old=key1_now;
		
		key2_now=Read_Key2;
		if(key2_old==1 && key2_now==0)   
		{
			key_pressed=key_pressed | 0x02;
		}		
		key2_old=key2_now;
		
		key3_now=Read_KeyEncoder;
		if(key3_old==1 && key3_now==0)   
		{
			key_pressed=key_pressed | 0x04;
		}		
		key3_old=key3_now;
		return key_pressed;
}


/*********************************************END OF FILE**********************/
