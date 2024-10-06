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
  
#include "bsp_DS18B20.h"   
 /**
  * @brief  初始化控DS18B20的IO
  * @param  无
  * @retval 无
  */
 

/**
  * @brief  DS18B20块用到的延时函数单位微妙us
  * @param  delay_num :延时数 （72M系统时钟，while函数 示波器测量延时时间 =420ns+ (delay_num-1) * 130ns ）
  * @retval None
  */
void DS18B20_delay(unsigned int delay_num)
{
  while(delay_num--);   
}
void DelayL(__IO uint32_t nCount)	 //简单的长延时函数
{
	for(; nCount != 0; nCount--);
}

/*学习板中连接至PA15，具有JTAG功能，初始化时需要屏蔽JTAG功能，开启普通IO工作*/

void DS18B20_GPIO_Config(void)
{			
	
		/*定义一个GPIO_InitTypeDef类型的结构体*/
		GPIO_InitTypeDef GPIO_InitStructure;

	
//	//打开GPIO口时钟和总线复用功能时钟，先打开复用才能修改是否停用复用功能
//		RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA | RCC_APB2Periph_AFIO,ENABLE);
//	
//		//关闭JTAG，使能SWD
//		GPIO_PinRemapConfig(GPIO_Remap_SWJ_JTAGDisable,ENABLE);
	
		/*开启LED相关的GPIO外设时钟*/
		RCC_APB2PeriphClockCmd(DS18B20_GPIO_CLK, ENABLE);
	
		/*选择要控制的GPIO引脚*/
		GPIO_InitStructure.GPIO_Pin = DS18B20_GPIO_PIN;	

		/*设置引脚模式为通用推挽输出*/
		GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_OD;   

		/*设置引脚速率为50MHz */   
		GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz; 

		/*调用库函数，初始化GPIO*/
		GPIO_Init(DS18B20_GPIO_PORT, &GPIO_InitStructure);	
		
		/*关掉外设*/
		GPIO_SetBits(DS18B20_GPIO_PORT, DS18B20_GPIO_PIN); // 拉高引脚
}

void DS18B20GPIO_Set_Pin_Output(void) {
		GPIO_InitTypeDef GPIO_InitStructure;
		GPIO_InitStructure.GPIO_Pin = DS18B20_GPIO_PIN;
		GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP; 
		GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz; 
		GPIO_Init(DS18B20_GPIO_PORT, &GPIO_InitStructure);	
}

void DS18B20GPIO_Set_Pin_Input(void) {
		GPIO_InitTypeDef GPIO_InitStructure;
  	GPIO_InitStructure.GPIO_Pin = DS18B20_GPIO_PIN;		 
		GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;   
		GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz; 
		GPIO_Init(DS18B20_GPIO_PORT, &GPIO_InitStructure);	
}

static void DS18B20_Start(void) {
		DS18B20GPIO_Set_Pin_Output(); // 设置为输出
		GPIO_ResetBits(DS18B20_GPIO_PORT, DS18B20_GPIO_PIN); // 拉低引脚 >1ms		
	  DS18B20_delay(30000); // 保持 约3.7ms  
		//GPIO_SetBits(DS18B20_GPIO_PORT, DS18B20_GPIO_PIN); // 拉高引脚 ,DS18B20接收到上升沿后会拉高15-60us
		//DS18B20_delay(150); // 等待约20us//
}

//DS18B20响应时，先拉低再拉高，然后出数据，数据以低电平起始
static void DS18B20_Check_Response_debug(void) {	
		DS18B20GPIO_Set_Pin_Input();// 切换为输入模式	
		while(GPIO_ReadInputDataBit(DS18B20_GPIO_PORT, DS18B20_GPIO_PIN)); // 等待DS18B20 拉低总线，1-》0响应，//DS18B20等待15-60us后，会拉低 60-240us

		while(!GPIO_ReadInputDataBit(DS18B20_GPIO_PORT, DS18B20_GPIO_PIN)); //被DS18B20被拉低，大概60-240us作为响应，等待拉低结束，传感器进入释放总线等待数据被读取//后等待释放总线，被上拉电阻拉高，总线被DS18B20拉低，拉低后直到重新被拉高
	  //while(GPIO_ReadInputDataBit(DS18B20_GPIO_PORT, DS18B20_GPIO_PIN)); // 等待 DS18B20 的拉高结束，后续输出数据，以拉低开始
	  DS18B20_delay(3200); // 等待约400us//
}

uint8_t DS18B20_Check_Response(void)
{
		uint16_t timecount=0;
	//1-主机输出复位信号：拉低>480us
		DS18B20GPIO_Set_Pin_Output(); // 设置为输出
		GPIO_ResetBits(DS18B20_GPIO_PORT, DS18B20_GPIO_PIN); // 拉低引脚 >1ms		
	  DS18B20_delay(5000); // 保持 约3.7ms
   
  //2-等待DS18B20做出响应  
		DS18B20GPIO_Set_Pin_Input();// 切换为输入模式	
		while(Get_DQ && (++timecount<100)) // 等待DS18B20 拉低总线，1-》0响应，//DS18B20等待15-60us后，会拉低 60-240us
	  {
			 DS18B20_delay(5);//约1us
		} 
		if(timecount>99)return 1; //超时无响应返回1
		timecount=0;
		while(!Get_DQ && ++timecount<240) // 等待DS18B20 释放总线，0-》1响应，//DS18B20等待15-60us后，会拉低 60-240us然后释放总线
	  {
			 DS18B20_delay(5);//约1us
		}
		if(timecount>239)return 1; //超时无响应返回1
		
	  DS18B20_delay(3200); // 等待约400us，确保DS18B20响应+高电平整个时间大于460us//
		return 0;
}

//写0-1的逻辑
/*
	0---拉低不少于60us
  1-  拉低1~15us后拉高
  写单周期不得少于60us
  思路：先拉低一定时间，如果是1-就提前拉高直道结束，否则一直为低，持续不少于60us后主动把总线拉高
*/
static void DS18B20_Write_Bit(uint8_t wbit) {
 
		DS18B20GPIO_Set_Pin_Output();
	  GPIO_WriteBit(DS18B20_GPIO_PORT,DS18B20_GPIO_PIN,Bit_RESET); 
	  DS18B20_delay(20); // 5等待约1us,20-约3us
		if(wbit==1) 
		{ 
			GPIO_WriteBit(DS18B20_GPIO_PORT, DS18B20_GPIO_PIN,Bit_SET); 			
		}			
	  DS18B20_delay(600); // 约65us
    GPIO_WriteBit(DS18B20_GPIO_PORT, DS18B20_GPIO_PIN, Bit_SET); //拉高
	 
}
/*
	向DS18B20写数据，低位在前高位在后
*/

void DS18B20_Write_Byte(uint8_t wByte)
{	
	uint8_t Mask=0x01;
	uint8_t i;
	for(i=0;i<8;i++)
	{
		if((wByte&Mask)==0)DS18B20_Write_Bit(0);
		else DS18B20_Write_Bit(1);
		Mask<<=1;	
	}	 
}

//写0-1的逻辑
/*
	0---拉低不少于60us
  1-  拉低1~15us后拉高
  写单周期不得少于60us
  思路：先拉低一定时间，如果是1-就提前拉高直道结束，否则一直为低，持续不少于60us后主动把总线拉高
*/
static uint8_t DS18B20_Read_Bit(void) { 
		uint8_t Rbit;
	
	  DS18B20GPIO_Set_Pin_Output();
	  GPIO_WriteBit(DS18B20_GPIO_PORT, DS18B20_GPIO_PIN, Bit_RESET); //拉低1us保证读写周期大于1us
	  DS18B20_delay(5); // 5等待约1us,20-约3us
		DS18B20GPIO_Set_Pin_Input();//释放总线
 	  DS18B20_delay(20); // 5等待约1us,20-约3us
		if(GPIO_ReadInputDataBit(DS18B20_GPIO_PORT, DS18B20_GPIO_PIN)==1) 
		{ 
			Rbit=1;
		}		
		else 
			Rbit=0;		
	  DS18B20_delay(500); // 约65us
    GPIO_WriteBit(DS18B20_GPIO_PORT, DS18B20_GPIO_PIN, Bit_SET); //拉高	 
		return Rbit;
}


static uint8_t DS18B20_Read_Byte(void) {
    uint8_t Bdat = 0;	
	  uint8_t i,j;
		for(i=0; i<8; i++) 
		{
			j = DS18B20_Read_Bit();		//从DS18B20读取一个bit
			Bdat = (Bdat) | (j<<i);
		}
		return Bdat;
}

/*
  读取温度：
*/
float DS18B20_ReadTemperature(void)
{
    uint8_t rawTemp1,rawTemp2;
    int16_t rawTemperature;
   
		if(DS18B20_Check_Response()) //初始化，如果DS18B20无响应，则返回1，
			return 99; //返回一个错误的值用于指示传感器无响应
    // 发送命令
    DS18B20_Write_Byte(0xCC); // Skip ROM
    DS18B20_Write_Byte(0x44); // Start conversion

    // 重置 DS18B20
		if(DS18B20_Check_Response())
			return 99;
    // 发送命令读取温度
    DS18B20_Write_Byte(0xCC); // Skip ROM
    DS18B20_Write_Byte(0xBE); // Read Scratchpad

    rawTemp1  = DS18B20_Read_Byte();
		rawTemp2  = DS18B20_Read_Byte();
    rawTemperature  =(rawTemp2 << 8)+rawTemp1;
    
		if(rawTemperature < 0)
			rawTemperature=~rawTemperature+1;
    // 转换为摄氏度
    return (float)rawTemperature * 0.0625;
}






/*********************************************END OF FILE**********************/
