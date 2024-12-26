/**
  ******************************************************************************
  * 202412《单片机原理及应用》综合实践考试
  ******************************************************************************
**/
#include "bsp_LRA.h"

 /**
  * @brief  初始化控制LED的IO
  * @param  无
  * @retval 无
  */
void LRA_GPIO_Config(void)
{		
		/*定义一个GPIO_InitTypeDef类型的结构体*/
		GPIO_InitTypeDef GPIO_InitStructure;
	
	//打开GPIO口时钟和总线复用功能时钟，先打开复用才能修改是否停用复用功能
		RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB | RCC_APB2Periph_AFIO,ENABLE);
	
		//关闭JTAG，使能SWD，PB3就能作为普通IO使用了
		GPIO_PinRemapConfig(GPIO_Remap_SWJ_JTAGDisable,ENABLE);
	
	
		/*开启LRA相关的GPIO外设时钟*/
		RCC_APB2PeriphClockCmd(LRA_GPIO_CLK, ENABLE);	   

	
/*lra端口初始化*/		
		/*选择要控制的GPIO引脚*/
		GPIO_InitStructure.GPIO_Pin = LRA_GPIO_PIN;	

		/*设置引脚模式为通用推挽输出*/
		GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;   

		/*设置引脚速率为50MHz */   
		GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz; 
	
		/*调用库函数，初始化GPIO*/
		GPIO_Init(LRA_GPIO_PORT, &GPIO_InitStructure);	 
	
    
		/*设定单片机上电初始化后lra的初始工作状态--不震动*/
    LRA_OFF;
}
