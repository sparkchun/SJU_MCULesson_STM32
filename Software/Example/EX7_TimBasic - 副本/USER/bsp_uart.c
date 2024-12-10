#include "bsp_uart.h"
#include "stdio.h"

void DebugUsart_Config(void)
{
	//USART端口工作设置内容：端口工作模式设置、工作参数设置、工作使能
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
	
	USART_Init(Debug_USARTx,&USART_InitStructure);
	
	USART_Cmd(Debug_USARTx,ENABLE);
}

///重定向c库函数printf到串口，重定向后可使用printf函数
int fputc(int ch, FILE *f)
{
		/* 发送一个字节数据到串口 */
		USART_SendData(Debug_USARTx, (uint8_t) ch);
		
		/* 等待发送完毕 */
		while (USART_GetFlagStatus(Debug_USARTx, USART_FLAG_TXE) == RESET);		
		return (ch);
}

void USART_SendByte(USART_TypeDef* USARTx,uint8_t data)
{
    while(!(USARTx->SR & USART_SR_TXE));  // 等待发送缓冲区空
    USARTx->DR = data;                     // 发送数据
}

