
#include "bsp_key.h"



static void NVIC_Configuration(void)
{
	NVIC_InitTypeDef  NVIC_InitStructure;
	
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_1);
	
	NVIC_InitStructure.NVIC_IRQChannel=KEY1_INT_EXIT_IRQ;//配置KEY1的中断信息
	
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority=1;
	
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1;
	
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
	
	NVIC_Init(&NVIC_InitStructure);	
	
	NVIC_InitStructure.NVIC_IRQChannel=KEY2_INT_EXIT_IRQ; //配置KEY2的中断号，因为其他设置和上面KEY1设置内容一直，所以可以只配置修改的部分后直接初始化
	
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority=1;	
	
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1;	
	
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
	
	NVIC_Init(&NVIC_InitStructure);	
}	

 /**
  * @brief  初始化控制LED的IO
  * @param  无
  * @retval 无
  */
void KEY_GPIO_Config_DEBUG(void)
{		
		/*定义一个GPIO_InitTypeDef类型的结构体*/
		GPIO_InitTypeDef GPIO_InitStructure;
	
	
		/*开启蜂鸣器相关的GPIO外设时钟*/
		RCC_APB2PeriphClockCmd( KEY1_GPIO_CLK | KEY2_GPIO_CLK, ENABLE);
	
/*KEY1端口初始化*/		
		/*选择要控制的GPIO引脚*/
		GPIO_InitStructure.GPIO_Pin = KEY1_GPIO_PIN;	

		/*设置引脚模式为通用推挽输出*/
		GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;   

		/*设置引脚速率为50MHz */   
		GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz; 
	
		/*调用库函数，初始化GPIO*/
		GPIO_Init(KEY1_GPIO_PORT, &GPIO_InitStructure);	 

/*KEY2端口初始化*/		
		/*选择要控制的GPIO引脚*/
		GPIO_InitStructure.GPIO_Pin = KEY2_GPIO_PIN;	

		/*设置引脚模式为通用推挽输出*/
		GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;   

		/*设置引脚速率为50MHz */   
		GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz; 
	
		/*调用库函数，初始化GPIO*/
		GPIO_Init(KEY2_GPIO_PORT, &GPIO_InitStructure);	 	
    
		/*设定单片机上电初始化后蜂鸣器的初始工作状态--不响*/
  
}



void KEY_GPIO_Config(void)
{		

			/*定义一个GPIO_InitTypeDef类型的结构体*/
		GPIO_InitTypeDef GPIO_InitStructure;
		/*开启按键相关的GPIO外设时钟*/
		RCC_APB2PeriphClockCmd( KEY1_GPIO_CLK | KEY2_GPIO_CLK, ENABLE);
	
/*KEY1端口初始化*/		
		/*选择要控制的GPIO引脚*/
		GPIO_InitStructure.GPIO_Pin = KEY1_GPIO_PIN;	

		/*设置引脚模式为通用推挽输出*/
		GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;   

		/*设置引脚速率为50MHz */   
		GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz; 
	
		/*调用库函数，初始化GPIO*/
		GPIO_Init(KEY1_GPIO_PORT, &GPIO_InitStructure);	



/*KEY2端口初始化*/		
		/*选择要控制的GPIO引脚*/
		GPIO_InitStructure.GPIO_Pin = KEY2_GPIO_PIN;	

		/*设置引脚模式为通用推挽输出*/
		GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;   

		/*设置引脚速率为50MHz */   
		GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz; 
	
		/*调用库函数，初始化GPIO*/
		GPIO_Init(KEY2_GPIO_PORT, &GPIO_InitStructure);	 	
    
		/*设定单片机上电初始化后蜂鸣器的初始工作状态--不响*/
  
}

void KEY_EXTI_GPIO_Config(void)
{
		/*定义一个EXTI_InitTypeDef类型的结构体*/		
	   EXTI_InitTypeDef EXTI_Initstructure;
	
		/*开启相关的复用功能AFIO外设时钟*/
		RCC_APB2PeriphClockCmd(GPIO_AFIO_CLK, ENABLE);
	
		NVIC_Configuration();//配置中断控制器
	
		/*配置KEY1对应EXTI1的输入线，告知端口port组别和具体引脚pin编号*/
    GPIO_EXTILineConfig(KEY1_INT_EXIT_PORTSOURCE,KEY1_INT_EXIT_PINSOURCE);
		
		EXTI_Initstructure.EXTI_Line = KEY1_INT_EXIT_LINE;
		
	/*EXTI1中断模式*/
		EXTI_Initstructure.EXTI_Mode = EXTI_Mode_Interrupt;
	
	/*设置触发的方式中断*/
		EXTI_Initstructure.EXTI_Trigger = EXTI_Trigger_Falling;
		
		EXTI_Initstructure.EXTI_LineCmd = ENABLE;
	
		EXTI_Init(&EXTI_Initstructure);
		
/*配置KEY2对应EXTI的信号源*/
    GPIO_EXTILineConfig(KEY2_INT_EXIT_PORTSOURCE,KEY2_INT_EXIT_PINSOURCE);
		
		EXTI_Initstructure.EXTI_Line = KEY2_INT_EXIT_LINE;
		
	/*EXTI1中断模式*/
		EXTI_Initstructure.EXTI_Mode = EXTI_Mode_Interrupt;
	
	/*设置下降沿中断*/
		EXTI_Initstructure.EXTI_Trigger = EXTI_Trigger_Falling;
		
		EXTI_Initstructure.EXTI_LineCmd = ENABLE;
	
		EXTI_Init(&EXTI_Initstructure);
}
 /**
  * @brief  按键扫描程序-状态机法
  * @param  无
  * @retval 按键值：0x01-key1按键，0x02-key2按键,0x03--key1和KEY2都被按下
  */
uint8_t KeyScan(void)
{
	static uint8_t KEY1_old,KEY2_old;//定义局部静态变量，用来存储上一次按键扫描时按键端口状态
	uint8_t KEY1_Now,KEY2_Now;//定义变量存储读取的当前按键IO口状态
	uint8_t Key_Num;//定义变量存储按键识别结果，0x01-key1按键，0x02-key2按键,0x03--key1和KEY2都被按下
	KEY1_Now=Read_Key1;//读取端口状态
	KEY2_Now=Read_Key2;
	if(KEY1_old==1 && KEY1_Now==0)//原来按键端口为1-未被按下，现在为0-被按下，则识别为按键动作
	{
		Key_Num=0x01;
	}
	if(KEY2_old==1 && KEY2_Now==0)//原来按键端口为1-未被按下，现在为0-被按下，则识别为按键动作
	{
		Key_Num|=0x02;
	}
	KEY1_old=KEY1_Now;//将当前按键状态值存储于KEY_old变量，作上一次状态作下次扫描使用
	KEY2_old=KEY2_Now;
	return Key_Num;	
}


