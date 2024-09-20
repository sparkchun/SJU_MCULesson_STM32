/*******************************************************************************
  * @file  HDL_WS2812B.c
  * @author  sparkstudio
  * @version  V1.0
  * @date  09/05/2024
  ******************************************************************************/ 
#include "BSP_GPIO_WS2812B.h"

 

/**
  * @brief  初始化IO控制口
  * @param  
  * @retval None
  */
void ws2811_init(void)
{
  GPIO_InitTypeDef  GPIO_InitStructure;
 	
  RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);	//使能PA端口时钟
	
  GPIO_InitStructure.GPIO_Pin = GPIO_Pin_7;  //WS2811-->PA.0 端口配置
  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;  //推挽输出
  GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz; //IO口速度为50MHz
  GPIO_Init(GPIOA, &GPIO_InitStructure);	 //根据设定参数初始化GPIOA.0
  GPIO_ResetBits(GPIOA,GPIO_Pin_7);	 //PA.0 输出低电平	
}


/**
  * @brief  ws281x模块用到的延时函数
  * @param  delay_num :延时数 （72M系统时钟，示波器测量延时时间 =420ns+ (delay_num-1) * 130ns ）
  * @retval None
  */
void ws281x_delay(unsigned int delay_num)
{
  while(delay_num--);   
}
/**
  * @brief  根据WS281x芯片时序图编写的发送0码，1码RESET码的函数
  * @param  
  * @retval None
  */
void ws281x_sendLow(void)   //发送0码
{
   WS2812B_HIGH; WS2812B_HIGH;WS2812B_HIGH;//约0.250ns
   WS2812B_LOW; //约0.250ns
   ws281x_delay(2); //420+260=680
}
void ws281x_sendHigh(void)   //发送1码
{
  WS2812B_HIGH;
  ws281x_delay(2);
  WS2812B_LOW;WS2812B_LOW;WS2812B_LOW;
//  ws281x_delay(1);
}
void ws2811_Reset(void)        //发送RESET码
{ 
  WS2812B_LOW; 
  ws281x_delay(1200);  
  
}



/**
  * @brief  发送点亮一个灯的数据（即24bit）
  * @param  dat：颜色的24位编码
  * @retval None
  */
void ws281x_sendOne(uint32_t dat)   
{
  uint8_t i;
  unsigned char byte;
  for(i = 24; i > 0; i--)
  {
    byte = ((dat>>i) & 0x01);  //位操作，读取dat数据的第i位
    if(byte == 1)
    {
      ws281x_sendHigh();
    }
    else
    {
      ws281x_sendLow();
    }
  }
}


void ws2811_OFF_ONE(void)        //灭灯
{  
  ws281x_sendOne(0);
}

 
