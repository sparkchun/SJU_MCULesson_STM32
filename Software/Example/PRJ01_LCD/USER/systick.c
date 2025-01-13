#include "systick.h"


// 初始化SysTick定时器
void SysTick_Init(void) 
{
    SysTick->LOAD = 0x00FFFFFF;  // 设置重装载值为最大值（24位）
    SysTick->VAL = 0;            // 清除当前值
    SysTick->CTRL = SysTick_CTRL_ENABLE_Msk;  // 启动SysTick
}
// 获取当前SysTick计数器的值
uint32_t SysTick_GetValue(void) 
{
    return SysTick->VAL;  // 读取当前计数器的值
}

/**  ms定时--用参考时钟=9MHz
   最大1864ms
**/
void SysTick_Delay_ms(uint32_t Nms)
{
	if(Nms>1863)Nms=1863;//对延时时长进行限制
	
	SysTick->CTRL=0;//关闭systick
	SysTick->LOAD=Nms*(9000-2); //N=t*9M/1000
	SysTick->VAL=0;//写CurrentValue寄存器，清空该寄存器同时将COUNTFLAG位清零
	SysTick->CTRL=1;//bit0=1启动systick；bit1=0禁止中断；bit2=0-设置参考时钟
	//等到计数结束
	while(!(SysTick->CTRL & (1<<16)));//如果bit16计数结束标识没有到1，就一直等待
	SysTick->CTRL=0; 
	SysTick->VAL=0;
}


/**  ms定时--用参考时钟=72MHz
   最大1864ms
**/
void SysTick_Delay_us(uint32_t Nus)
{
	if(Nus>230000)Nus=230000;//对延时时长进行限制	
	SysTick->CTRL=0;//关闭systick
	if(Nus==1)SysTick->LOAD=Nus*1;
	else SysTick->LOAD=Nus*72-140; //N=t*72M/1000 000  //
	SysTick->VAL=0;//写CurrentValue寄存器，清空该寄存器同时将COUNTFLAG位清零
	SysTick->CTRL=5;//bit0=1启动systick；bit1=0禁止中断；bit2=1-设置参考时钟
	//等到计数结束
	while(!(SysTick->CTRL & (1<<16)));//如果bit16计数结束标识没有到1，就一直等待
	SysTick->CTRL=0; 
	SysTick->VAL=0;
}
