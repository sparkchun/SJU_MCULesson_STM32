#ifndef __BSP_EC11_H
#define	__BSP_EC11_H


#include "stm32f10x.h"

/* 定义EC11连接的GPIO端口, 用户只需要修改下面的代码即可改变控制的LED引脚 */


void EC11_GPIO_Config(void);

#define Encoder_GPIO_CLK            RCC_APB2Periph_GPIOB
#define Encoder_GPIO_PORT           GPIOB

#define Encoder_A_GPIO_PIN     GPIO_Pin_4   //选择编码开关A相
#define Encoder_B_GPIO_PIN     GPIO_Pin_5   //选择编码开关B相
#define Encoder_KEY_GPIO_PIN       GPIO_Pin_12 //选择编码开关-按键

//获取CLK引脚的状态
#define GET_Encoder_A_STATE    GPIO_ReadInputDataBit(Encoder_GPIO_PORT, Encoder_A_GPIO_PIN)
//获取DT引脚的状态
#define GET_Encoder_B_STATE    GPIO_ReadInputDataBit(Encoder_GPIO_PORT, Encoder_B_GPIO_PIN)
//获取SW引脚的状态
#define GET_Encoder_KEY_STATE       GPIO_ReadInputDataBit(Encoder_GPIO_PORT, GPIO_Encoder_SW)

//定时器扫描
#define BSP_TIMER_RCC                RCC_APB1Periph_TIM3     // 定时器时钟
#define BSP_TIMER3                    TIM3                    // 定时器
#define BSP_TIMER3_IRQ                TIM3_IRQn               // 定时器中断
#define BSP_TIMER3_IRQHANDLER         TIM3_IRQHandler         // 定时器中断服务函数

void Encoder_GPIO_Config(void);//旋转编码器初始化
unsigned char Encoder_Sw_Down(void);//编码器是否按下
int Encoder_Rotation_left(void);//左转服务函数
int Encoder_Rotation_right(void);//右转服务函数

int Encoder_Scanf(void);


#endif /* __EC11_H */
