#incldue "systick_delay.h"

//systick时钟设置
void Systick_Delay(void)
{
	SysTick_CLKSourceConfig(SysTick_CLKSource_HCLK_Div8);	//选择外部时钟  HCLK/8
}

//延时Nms
//注意Nms的范围
//Nms<=0xffffff*8/SYSCLK
//对72M条件下,Nms<=1864 
//采用系统内核
void Delay_Nms(uint16_t Nms)
{
	SysTick->LOAD=(u32)Nms*9000; //给重装载寄存器赋值，9000时，将产生1ms的时基 
  SysTick->CTRL|=0x01;               //开始倒数    
  while((SysTick->CTRL&(1<<16))==0); //等待时间到达0，countflag设置为1 
  SysTick->CTRL=0X00000000;         //关闭计数器
  SysTick->VAL=0X00000000;           //清空计数器 ，复位countflag位 
}

void Delay_Nus(uint32_t Nus)
{
  SysTick->LOAD=Nus*9;       //时间加载      
  SysTick->CTRL|=0x01;            //开始倒数    
  while(!(SysTick->CTRL&(1<<16)));//等待时间到达 
  SysTick->CTRL=0X00000000;       //关闭计数器
  SysTick->VAL=0X00000000;        //清空计数器 
}	