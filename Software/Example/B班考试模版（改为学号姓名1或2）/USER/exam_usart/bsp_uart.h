/**
  ******************************************************************************
  * 202412《单片机原理及应用》综合实践考试
  ******************************************************************************
**/
#ifndef _BSP_UART_H
#define _BSP_UART_H

#include "stm32f10x.h"

//设置用于调试的USART口---usart1
	//复用功能端口配置
#define Debug_USARTx 						      USART1
#define Debug_USART_CLK 							RCC_APB2Periph_USART1
#define Debug_USART_PABxCLKCmd 				RCC_APB2PeriphClockCmd
#define Debug_USART_BAUDRATE					115200

	//usart 对应的GPIO口配置
#define Debug_USART_GPIO_CLK          RCC_APB2Periph_GPIOA
#define Debug_USART_GPIO_APBxClkCmd   RCC_APB2PeriphClockCmd

#define Debug_USART_Tx_GPIO_PORT	    GPIOA			 	
#define Debug_USART_Tx_GPIO_PIN				GPIO_Pin_9   //Txd发送引脚
#define Debug_USART_Rx_GPIO_PORT			GPIOA		
#define Debug_USART_Rx_GPIO_PIN				GPIO_Pin_10  //Rxd发送引脚

void DebugUsart_Config(void);
void USART_SendByte(USART_TypeDef* USARTx,char data);
void USART_SendString(USART_TypeDef* USARTx,char *str);
#endif

