/**
	@Function:外设功能实现测试
**/

#ifndef _PERPHTEST_H
#define _PERPHTEST_H
 
#include "stm32f10x.h" 

/*bsp Header files*/
#include "bsp_led.h"
#include "bsp_buzzer.h"
#include "bsp_key.h"
#include "bsp_lra.h"
#include "bsp_seg7.h" 



void LED_Flash_Task1(void);
void LED_Flash_Task2(void);
void LED_Flash(void);
void Buzzer_beep(void);
void Loop_Task(void);
void Loop_Task_KEY(void);
void LRA_Test(void);
void Seg7_Test(void);

#endif

