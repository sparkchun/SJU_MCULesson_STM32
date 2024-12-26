/**
  ******************************************************************************
  * 202412《单片机原理及应用》综合实践考试
  ******************************************************************************
**/
#include "bsp_seg7.h"

/*
 74HC595 drive 7seg LED CA-ComAnode  共阴
 数码管与74HC595输出之间的连线
 7SEG_LED		C	B	A	G	F	E	D	DP
	74HC595 	7	6	5	4	3	2	1	0
*/
unsigned char pnDigitalFontTable[]={  //共阴段码 ,显示0调用pnDigitalFontTable[0]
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

 /**
  * @brief  初始化控制H595的IO
  * @param  无
  * @retval 无
  */
void H595_GPIO_Config(void)
{		
		/*定义一个GPIO_InitTypeDef类型的结构体*/
		GPIO_InitTypeDef GPIO_InitStructure;
	
		/*开启LED相关的GPIO外设时钟*/
		RCC_APB2PeriphClockCmd(H595_GPIO_CLK, ENABLE);
	
/*LED4-6端口初始化*/		
		/*选择要控制的GPIO引脚*/
		GPIO_InitStructure.GPIO_Pin = H595_SDAT_GPIO_PIN|H595_STCP_GPIO_PIN|H595_SHCP_GPIO_PIN;	

		/*设置引脚模式为通用推挽输出*/
		GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;   

		/*设置引脚速率为50MHz */   
		GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz; 
	
		/*调用库函数，初始化GPIO*/
		GPIO_Init(H595_GPIO_PORT, &GPIO_InitStructure);	 
    
		/*设定单片机上电初始化后LED的初始工作状态 */

}

 /**
  * @brief  驱动74HC595输出数据,单片机通过SDATA数据线，将数码管显示的字符码发给595芯片
  * @param  sdat-数码管显示段码
  * @retval 无
  */

void SendTo_595(uint8_t sdat)
{
	sdat=pnDigitalFontTable[sdat];
	uint8_t i,index=0x80;//0X80=b1000 0000
	for(i=0;i<8;i++)
	{  H595_SHCP_L;		
		if((sdat&index)==0)H595_SDAT_L;//与运算，取一位数据，如果结果是0，那输出0
		else H595_SDAT_H;//否则输出高电平1
		index>>=1;		
		H595_SHCP_H;//移位脉冲上升沿，将数据送给595输出
	}
	//一个字节内容全部送给595之后，595一次性输出给数码管
	H595_STCP_L;
	H595_STCP_H;//产生一个锁存输出脉冲上升沿，将595存储8位数据一次性输出	
}
