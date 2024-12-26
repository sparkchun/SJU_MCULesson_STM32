/**
  ******************************************************************************
  * 202412《单片机原理及应用》综合实践考试
  ******************************************************************************
**/
#include "systick_delay.h"


//设置SYSTICK的时钟来源--参考时钟的频率
void Systick_config_HCLK(void)
{
	SysTick_CLKSourceConfig(SysTick_CLKSource_HCLK_Div8);	//选择外部时钟  HCLK/8
}

/*******
  @SysTick实现ms级延时
     内核频率=72/8=9MHz 
     9000 000个脉冲为1秒，1ms时间对应的脉冲数为9000
     控制寄存器：关闭中断功能、时钟源选择内部系统内核时钟
********/
void SysTickDelay_Nms(u32 Nms)
{ 
		if(Nms>2090)Nms=2090;					//load值超界处理
    SysTick->CTRL=0;  //关闭减计数器
	  SysTick->LOAD=Nms*(9000-8);  //设置计数器自动加载值
	  SysTick->VAL = 0;        //清除当前计数值并自动加载LOAD值，同时复位COUNTFLAG位
		SysTick->CTRL=1;				//设置时钟源为参考时钟、启动计数器(该命令后计数器立刻开始工作) 
	  while(!(SysTick->CTRL&(1<<16)));//等待，直到计数直到0
	  SysTick->CTRL=0X00000000;  //关闭减计数器
}  

//延时us           
void SysTickDelay_Nus(u32 Nus)
{ 
	if(Nus>233000)Nus=233000;					//load值超界处理
  SysTick->LOAD=Nus*72-140;            //时间加载   
	SysTick->VAL = 0;        					//清除当前计数值并自动加载LOAD值，同时复位COUNTFLAG位	
  SysTick->CTRL =0x05;            //启动减计数器，开始倒数、选择内核时钟    
  while(!(SysTick->CTRL&(1<<16)));//等待时间到达 
  SysTick->CTRL=0X00000000;       //关闭计数器
  SysTick->VAL=0;        //清空计数器     
}
