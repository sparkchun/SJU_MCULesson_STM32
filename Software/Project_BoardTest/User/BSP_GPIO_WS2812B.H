/*******************************************************************************
  * @file  HDL_WS2812B.h
  * @author  huiyang
  * @version  V1.0
  * @date  01/21/2022
  ******************************************************************************/ 
#ifndef _BSP_GPIO_WS2812B_H
#define _BSP_GPIO_WS2812B_H

#include "stm32f10x.h"

#define WS2812B_PIN    GPIO_Pin_7
#define WS2812B_PORT   GPIOA
#define WS2812B_HIGH   GPIOA->ODR |= (1 << 7) 		 //120ns¸ßµçÆ½GPIO_SetBits(WS2812B_PORT,WS2812B_PIN)
#define WS2812B_LOW	   GPIOA->ODR &= ~(1 << 7)//   //120ns  GPIO_ResetBits(WS2812B_PORT,WS2812B_PIN)

#define MAX_COLOUR 0xff


void ws2811_init(void);
void ws281x_delay(unsigned int delay_num);
void ws281x_sendLow(void);  //·¢ËÍ0Âë
void ws281x_sendHigh(void);   //·¢ËÍ1Âë
void ws2811_Reset(void);        //·¢ËÍRESETÂë
void ws281x_sendOne(uint32_t dat);
void ws2811_OFF_ONE(void);        //·¢ËÍRESETÂë
void ws281x_sendOneRGB(uint8_t r,uint8_t g,uint8_t b);
void RGB_Breath(void) ;
#endif
