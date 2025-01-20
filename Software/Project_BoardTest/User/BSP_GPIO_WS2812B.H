/*
 * @Author: sparkchun 419785598@qq.com
 * @Date: 2025-01-02 10:14:20
 * @LastEditors: sparkchun 419785598@qq.com
 * @LastEditTime: 2025-01-19 02:05:23
 * @FilePath: \SJU_MCULesson_STM32\Software\Project_BoardTest\User\BSP_GPIO_WS2812B.H
 * @Description: 
 * 
 * Copyright (c) 2025 by ${git_name_email}, All Rights Reserved. 
 */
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
#define WS2812B_HIGH   GPIOA->ODR |= (1 << 7) 		 //120ns�ߵ�ƽGPIO_SetBits(WS2812B_PORT,WS2812B_PIN)
#define WS2812B_LOW	   GPIOA->ODR &= ~(1 << 7)//   //120ns  GPIO_ResetBits(WS2812B_PORT,WS2812B_PIN)

#define MAX_COLOUR 0xff


void ws2811_init(void);
void ws281x_delay(unsigned int delay_num);
void ws281x_sendLow(void);  //����0��
void ws281x_sendHigh(void);   //����1��
void ws2811_Reset(void);        //����RESET��
void ws281x_sendOne(uint32_t dat);
void ws2811_OFF_ONE(void);        //����RESET��
void ws281x_sendOneRGB(uint8_t r,uint8_t g,uint8_t b);
void RGB_Breath(void) ;
void rainbowCycle(uint8_t wait);
int displayCharacter(char character);
int displayString(const char* str);
void testWS2812B_Connection(uint16_t delay_ms);
void debugCharacter(char ch, uint8_t color);
void testFontData(uint16_t delay_ms);
int displayScrollString(const char* str, uint16_t scrollDelay);
#endif
