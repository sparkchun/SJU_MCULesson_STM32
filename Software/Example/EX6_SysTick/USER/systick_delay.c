#include "systick_delay.h"


//设置SYSTICK的时钟来源--内核时钟的频率
void Systick_Delay(void)
{
	SysTick_CLKSourceConfig(SysTick_CLKSource_HCLK_Div8);	//选择外部时钟  HCLK/8
}


//延时Nms
//注意Nms的范围
//Nms<=0xffffff*8/SYSCLK
//对72M条件下,Nms<=1864 
void Delay_Nms(u16 Nms)
{    
  SysTick->LOAD=(u32)Nms*9000; //给重装载寄存器赋值，9000时，将产生1ms的时基 
  SysTick->CTRL|=0x01;               //开始倒数    
  while(!(SysTick->CTRL&(1<<16))); //等待时间到达0，控制寄存器的bit16 countflag会置位=1 
  SysTick->CTRL=0X00000000;         //关闭计数器
  SysTick->VAL=0X00000000;           //清空计数器，同时硬件会自动清除countflag标识位     
}  

//延时us           
void Delay_Nus(u32 Nus)
{ 
  SysTick->LOAD=Nus*9;       //时间加载      
  SysTick->CTRL|=0x01;            //启动减计数器，开始倒数    
  while(!(SysTick->CTRL&(1<<16)));//等待时间到达 
  SysTick->CTRL=0X00000000;       //关闭计数器
  SysTick->VAL=0X00000000;        //清空计数器     
}
