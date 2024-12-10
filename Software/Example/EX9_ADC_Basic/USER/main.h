#ifndef _MAIN_H
#define _MAIN_H


#include "stm32f10x.h" 
#include "stm32f10x_it.h"

#include "bsp_led.h"
#include "bsp_buzzer.h"
#include "bsp_key.h"
#include "bsp_LRA.h"
#include "bsp_seg7.h"

#include "hwtest.h"

int8_t Seg7_num=0;
uint8_t KEY1_Pressed;
uint8_t KEY2_Pressed;

#endif