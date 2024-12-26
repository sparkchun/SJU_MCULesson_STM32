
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


/**
  * @brief  硬件初始化函数
  * @param  None
  * @retval int
**/
void HW_Init(void)
{

}
/**
  * @brief  main函数
  * @param  None
  * @retval int
**/
int main(void)
{
	HW_Init();//硬件初始化
	while(1)
	{  
		

	}
}

