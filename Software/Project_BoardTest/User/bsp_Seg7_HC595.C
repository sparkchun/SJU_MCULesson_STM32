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
 数码管与74HC595输出之间的连线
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

void Delay_595(__IO uint32_t nCount)	 //简单的延时函数
{
	nCount=nCount*0xffff;
	for(; nCount != 0; nCount--);
}

//根据输入的字符返回字库中的位置如输入‘b’或者‘B’返回字库中数组下标 11
uint8_t GetChar_Index(uint8_t sdat)
{
	uint8_t numBase=10;//字母A的下标作为基础地址
	if(sdat>('0'-1) && sdat<('9'+1))sdat=sdat-'0';
	else 
	{
		switch(sdat)
		{
			case 'a':
			case 'A':sdat=numBase;
						break;
			case 'b':
			case 'B':sdat=numBase+1;
						break;
			case 'c': 
			case 'C':sdat=numBase+2;
						break;
			case 'd': 
			case 'D':sdat=numBase+3;
						break;
			case 'e': 
			case 'E':sdat=numBase+4;
						break;
			case 'f': 
			case 'F':sdat=numBase+5;
						break;
			case 'h': 
			case 'H':sdat=numBase+6;
						break;
			case 'l': 
			case 'L':sdat=numBase+7;
						break;
			case 'n': 
			case 'N':sdat=numBase+8;
						break;
			case 'u': 
			case 'U':sdat=numBase+9;
						break;
			case 'p': 
			case 'P':sdat=numBase+10;
						break;
			case 'o': 
			case 'O':sdat=numBase+11;
						break;
			case '-':sdat=numBase+12;
						break;
			case ' ':sdat=numBase+13;
						break;
			case '.':sdat=numBase+14;
						break;
			default:sdat=100;//如果不是字库表中的字符,返回超过下标界限的值
				break;
		}	
	}
	return sdat; 	
}
/*
		功能：向74HC595发送一个字节数据，驱动数码管显示
          *将一个字节的8位数据分8次输出，高位数据在前MSB**
    入口参数：数码管显示段码值-字库值(根据电路实际情况获得)
*/
void SendCode_595(uint8_t sdat)
{ 
	unsigned char i,Mask;
	Mask=0x80;
	for(i=0;i<8;i++)
	{
		HC595_SHCLK_L;
		if((sdat&Mask)==0)HC595_DATA_L;
		else HC595_DATA_H;
		Mask>>=1;		
		HC595_SHCLK_H;
	}	 
	HC595_STCLK_L;
	HC595_STCLK_H;
}

/*
		功能：根据输入字符转为字库数组下标值，并取出对应字库内容输出到数码管
          
    入口参数：要显示的内容
    返回值：0-要显示内容在字库中  1-下标超界，不存在相应显示字符
*/
uint8_t SendChar_Seg7(uint8_t sdat)
{
	uint8_t temp;
	temp=sizeof(pnDigitalFontTable) / sizeof(pnDigitalFontTable[0]);
	
	if(sdat>9)
			sdat=GetChar_Index(sdat);
	
	if(sdat>(temp-1))//检测下标超界
	{
		SendCode_595(0x10);
		return 1;
	}
	SendCode_595(pnDigitalFontTable[sdat]);
	return 0;	
}


/*****************  发送字符串 **********************/
void SendString_Seg7(char *str,uint16_t interval)
{
	unsigned int k=0;
  do 
  {
		SendChar_Seg7(*(str + k));
		k++;
		Delay_595(interval);
  } while(*(str + k)!='\0');  
 
}

/**
  * @brief  初始化控制74HC595的IO
  * @param  无
  * @retval 无
  */
void Seg7_GPIO_Config(void)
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


  
