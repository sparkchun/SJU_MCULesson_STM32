/**
  ******************************************************************************
  * 202412《单片机原理及应用》综合实践考试
  ******************************************************************************
**/
#include "bsp_tim.h"

void Tim_Init_Config(void)
{
		TIM_TimeBaseInitTypeDef  TIM_TimeBaseStructure;
	
	// 开启定时器时钟,即内部时钟CK_INT=72M
    BASIC_TIM_APBxClock_FUN(BASIC_TIM_CLK, ENABLE);
	
		//定义总线时钟分频系数	TIM_Prescaler和TIM_Period两者的值须配合计算
		TIM_TimeBaseStructure.TIM_Prescaler = BASIC_TIM_Prescaler;
		//脉冲计数周期值，一个重载周期多少个脉冲 
		TIM_TimeBaseStructure.TIM_Period  = BASIC_TIM_Period;
		//定时器计数模式--向上计数
		TIM_TimeBaseStructure.TIM_CounterMode = TIM_CounterMode_Up;
		// 时钟分频因子 --设置不同系数，观察对计数脉冲周期（频率）的影响
		TIM_TimeBaseStructure.TIM_ClockDivision = TIM_CKD_DIV4;
		// 重复计数寄存器，著有TIM1和TIM8有这个单元，才需要设置，通用定时器赋值0
		TIM_TimeBaseStructure.TIM_RepetitionCounter = 0;
	  
	  // 初始化定时器
    TIM_TimeBaseInit(BASIC_TIM, &TIM_TimeBaseStructure);	
	
		//清除计数器更新标识
		TIM_ClearFlag(BASIC_TIM,TIM_FLAG_Update);
	  //开启定时器中断更新使能
		TIM_ITConfig(BASIC_TIM , TIM_IT_Update ,ENABLE);
			// 使能计数器
    TIM_Cmd(BASIC_TIM, ENABLE); 
}



//定时器中断设置
void Tim_NVIC_Init_Config(void)
{
	    NVIC_InitTypeDef NVIC_InitStructure; 
    // 设置中断组为0
    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_0);		
		// 设置中断来源
    NVIC_InitStructure.NVIC_IRQChannel = BASIC_TIM_IRQ ;	
		// 设置抢占优先级为 0
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;	 
	  // 设置响应优先级为3
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 3;	
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStructure);
}
//定时器设置、中断设置初始化
void Tim_Config_NVIC_Init(void)
{
	Tim_Init_Config();
	Tim_NVIC_Init_Config();
}
