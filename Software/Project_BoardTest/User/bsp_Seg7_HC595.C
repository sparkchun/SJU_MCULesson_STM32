/*******************************************************************************
  * @file  Seg7_HC595.c
  * @author  sparkstudio
  * @version  V1.0
  * @date  09/05/2024
  ******************************************************************************/ 
#include "bsp_Seg7_HC595.h"

#define Seg7_CA 0  //实际连接的数码管类型选择：0- 共阴   1-共阳
/*
 74HC595 drive 7seg LED CA-ComAnode  共阴
 7SEG_LED		C	B	A	G	F	E	D	DP
	74HC595 	7	6	5	4	3	2	1	0
*/
unsigned char pnDigitalFontTable[]={  //共阴段码 
					0xEE,  //"0"
					0xC0,  //"1"
					0x76,  //"2"
					0xF2,  //"3"
					0xD8,  //"4"
					0xBA,  //"5"
					0xBE,  //"6"
					0xE0,  //"7"
					0xFE,  //"8"
					0xFA,  //"9"
					0xFC,  //"A"
					0x9E,  //"b"
					0x2E,  //"C"
					0xD6,  //"d"
					0x3E,  //"E"
					0x3C,  //"F"
					0xDC,  //"H"
					0x0E,  //"L"
					0xEC,  //"n"
					0xCE,  //"u"
					0x7C,  //"P"
					0x96,  //"o"
					0x10,  //"-"
					0x00,  //熄灭
					0x01  //"."
};

//dat 高位在前-MSB    
void Seg7Module_SendByte(unsigned char Odat)
{
	unsigned char i,Mask;
	
	switch(Odat)
	{
		case 'H':
		case 'h':Odat=16;
					break;
		case 'L':
		case 'l':	Odat=17;					
					break;
		case '-':Odat=22;break;			
		default:break;
		
	}
	if(Odat<26)//防止段码下标超界
	{	 
		if(Seg7_CA==0)  Odat=pnDigitalFontTable[Odat];//共阴
		else Odat=~pnDigitalFontTable[Odat];//如果是共阳数码管，数码管点亮方式与共阴的相反，所欲对断码每一位进行取反
	}
	else Odat=pnDigitalFontTable[23]; //超过了下标就显示“-”
	
	Mask=0x80;
	for(i=0;i<8;i++)
	{
		HC595_SHCLK_L;
		if((Odat&Mask)==0)HC595_DATA_L;
		else HC595_DATA_H;
		Mask>>=1;		
		HC595_SHCLK_H;
	}	 
	HC595_STCLK_L;
	HC595_STCLK_H;
}

/**
  * @brief  初始化控制LRA的IO
  * @param  无
  * @retval 无
  */
void HC595_GPIO_Config(void)
{		
	
		/*定义一个GPIO_InitTypeDef类型的结构体*/
		GPIO_InitTypeDef GPIO_InitStructure;
	
	//打开GPIO口时钟
		RCC_APB2PeriphClockCmd(HC595_GPIO_RCC_CLK,ENABLE);	
 
	
		/*选择要控制的GPIO引脚*/
		GPIO_InitStructure.GPIO_Pin = HC595_DATA_GPIO_PIN|HC595_SH_GPIO_PIN|HC595_ST_GPIO_PIN;	

		/*设置引脚模式为通用推挽输出*/
		GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;   

		/*设置引脚速率为50MHz */   
		GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz; 

		/*调用库函数，初始化GPIO*/
		GPIO_Init(HC595_GPIO_PORT, &GPIO_InitStructure);	
		
		/*关掉外设*/ 
	
}


  
