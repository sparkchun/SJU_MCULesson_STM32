/**
  Ó²¼þ¹¦ÄÜ²âÊÔ
**/

#ifndef _HWTEST_H
#define _HWTEST_H

#include "stm32f10x.h" 
#include "stm32f10x_it.h"
#include "bsp_led.h"
#include "bsp_buzzer.h"
#include "bsp_key.h"
#include "bsp_LRA.h"
#include "bsp_seg7.h"

void LED_Flash_Task1(void);
void LED_Flash_Task2(void);
void LED_Flash(void);
void Buzzer_beep(void);
void Loop_Task(void);
void Key1_Task(void);
void Key2_Task(void);
void KeyB_Task(void);
void LRA_FOR_KEY(void);
void Loop_Task_KEY(void);
void LRA_Test(void);
void Seg7_Test(void);





#endif
