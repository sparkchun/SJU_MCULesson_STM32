/**
  ******************************************************************************
  * 202412《单片机原理及应用》综合实践考试
  ******************************************************************************
**/
#include "bsp_uart.h"
#include "stdio.h"

#ifndef __MICROLIB
//start 退出半主机模式，默认是开启半主机模式
   /***启用以下代码、去掉“use microlib的复选框”，可让printf和自定义的USART_SendString都能工作**/
#pragma import(__use_no_semihosting)             
//标准库需要的支持函数                 
struct __FILE 
{ 
	int handle; 

}; 

FILE __stdout;       
//定义_sys_exit()以避免使用半主机模式    
void _sys_exit(int x) 
{ 
	x = x; 
} 
//end  退出半主机模式
#endif

void DebugUsart_Config(void)
{
	//USART端口工作设置内容：1)端口工作模式设置、3)工作参数设置、3)工作使能
	GPIO_InitTypeDef GPIO_InitStructure;      //usart的端口工作模式设置
	
//1-GPIO参数设置	
		// 打开串口GPIO的时钟
	Debug_USART_GPIO_APBxClkCmd(Debug_USART_GPIO_CLK,ENABLE);
	
	Debug_USART_PABxCLKCmd(Debug_USART_CLK,ENABLE);
	
	//设置usart_tx的端口--输出
	GPIO_InitStructure.GPIO_Pin=Debug_USART_Tx_GPIO_PIN;
	GPIO_InitStructure.GPIO_Mode=GPIO_Mode_AF_PP;
	GPIO_InitStructure.GPIO_Speed=GPIO_Speed_50MHz;
	GPIO_Init(Debug_USART_Tx_GPIO_PORT,&GPIO_InitStructure);
	//设置usart_Rx的端口--输入
	GPIO_InitStructure.GPIO_Pin=Debug_USART_Rx_GPIO_PIN;
	GPIO_InitStructure.GPIO_Mode=GPIO_Mode_IN_FLOATING;
	GPIO_Init(Debug_USART_Rx_GPIO_PORT,&GPIO_InitStructure);	
	
//2-UART外设功能参数设置
	USART_InitTypeDef USART_InitStructure;		//工作参数设置
	//设置波特率
	USART_InitStructure.USART_BaudRate=Debug_USART_BAUDRATE;
	//设置 帧数组字长-8位
	USART_InitStructure.USART_WordLength=USART_WordLength_8b;
	//设置 停止位-1位
	USART_InitStructure.USART_StopBits=USART_StopBits_1;
	//设置 奇偶校验-无
	USART_InitStructure.USART_Parity=USART_Parity_No;
	//设置 工作模式-收、发
	USART_InitStructure.USART_Mode=USART_Mode_Rx|USART_Mode_Tx;
	//设置 硬件流控-无
	USART_InitStructure.USART_HardwareFlowControl=USART_HardwareFlowControl_None;
	//完成串口初始化
	USART_Init(Debug_USARTx,&USART_InitStructure);
	
	
	
	USART_Cmd(Debug_USARTx,ENABLE);//使能串口
	
	// 配置 NVIC
	NVIC_InitTypeDef NVIC_InitStructure;
	NVIC_InitStructure.NVIC_IRQChannel = USART1_IRQn;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1;
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
	NVIC_Init(&NVIC_InitStructure);
	
	//USART_ITConfig(Debug_USARTx,USART_IT_RXNE,ENABLE);//开启接收中断
}



void USART_SendByte(USART_TypeDef* USARTx,char data)
{
    while(!(USARTx->SR & USART_SR_TXE));  // 等待发送缓冲区空
    USARTx->DR = data;                     // 发送数据
}

void USART_SendString(USART_TypeDef* USARTx,char *str)
{
		uint8_t k=0; //此处不赋初值	 
    do
		{
			USART_SendByte(USARTx,*(str + k));
			k++;			
		}while(*(str+k)!='\0');			
}

int fputc(int ch, FILE *f)
{
    USART_SendByte(Debug_USARTx, (uint8_t)ch); // 发送字符到USART
    return ch;
}


