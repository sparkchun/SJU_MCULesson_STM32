#include "systick.h"

//systick
void NVIC_SysTick_SetPriority(IRQn_Type IRQn, uint32_t priority)
{
  if(IRQn < 0) {
    SCB->SHP[((uint32_t)(IRQn) & 0xF)-4] = ((priority << (8 - __NVIC_PRIO_BITS)) & 0xff); } /* set Priority for Cortex-M3 System Interrupts */
  else {
    NVIC->IP[(uint32_t)(IRQn)] = ((priority << (8 - __NVIC_PRIO_BITS)) & 0xff);    }        /* set Priority for device specific Interrupts  */
}

//systick中断初始化
void SysTick_Int_1msConfig(void)
{   
	SysTick->CTRL  =0;	//关闭计数器
  SysTick->LOAD  = 72000 - 1;      /* set reload register  1ms的计数值*/
  NVIC_SysTick_SetPriority (SysTick_IRQn, (1<<__NVIC_PRIO_BITS) - 1);  /* set Priority for Cortex-M0 System Interrupts */
  SysTick->VAL   = 0;                                          /* Load the SysTick Counter Value */
  SysTick->CTRL  = 0x7;  /*bit0=1 开启定时器 bit1=1 -开启systick中断功能   bit2=1 选择内核72MHz时钟*/
	
}

//用参考时钟作为时钟源f=9MHz，最大定时1864ms
//
void Delay_ms_SysTick(uint32_t Nms)
{
	if(Nms>1863)Nms=1863;//定时最大值（计数最大值）限制
	SysTick->CTRL=0;	//关闭计数器
	SysTick->LOAD=Nms*(9000-1);  //n=t*f/1000  ms
	SysTick->VAL=0;  //软件写，情况龙value值，同时会将COUNTFLAG复位
	SysTick->CTRL=0x01; //设置工作模式：bit0=1开启计数器	,选择参考时钟bit2=0
	//计数器已启动，下面等待计数结束,读bit16
	while(!(SysTick->CTRL & (1<<16)));//只要读出的是0，则继续等待。计数到0时！1=0退出
	SysTick->CTRL=0;	//工作完成，关闭计数器
	SysTick->VAL=0; //复位相关位置
}
//用内核时钟作为时钟源f=72MHz，最大定时233ms
//
void Delay_us_SysTick(uint32_t Nus)
{
	if(Nus>232000)Nus=232000;//定时最大值（计数最大值）限制
	SysTick->CTRL=0;	//关闭计数器
	SysTick->LOAD=Nus*72-85;  //n=t*f/1000 000  us
	SysTick->VAL=0;  //软件写，情况龙value值，同时会将COUNTFLAG复位
	SysTick->CTRL=0x05; //设置工作模式：bit0=1开启计数器	,选择参考时钟bit2=1   
	//计数器已启动，下面等待计数结束,读bit16
	while(!(SysTick->CTRL & (1<<16)));//只要读出的是0，则继续等待。计数到0时！1=0退出
	SysTick->CTRL=0;	//工作完成，关闭计数器
	SysTick->VAL=0; //复位相关位置
}
