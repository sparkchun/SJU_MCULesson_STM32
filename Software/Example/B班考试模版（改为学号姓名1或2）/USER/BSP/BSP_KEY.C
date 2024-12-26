/**
  ******************************************************************************
  * 202412《单片机原理及应用》综合实践考试
  ******************************************************************************
**/
#include "bsp_key.h"
#include "systick.h"
 /**
  * @brief  初始化KEY的IO
  * @param  无
  * @retval 无
  */
	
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
static void NVIC_Configuration(void)
{
	NVIC_InitTypeDef  NVIC_InitStructure;
	
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_1);
	
	NVIC_InitStructure.NVIC_IRQChannel=KEY1_INT_EXTI_IRQ;//配置KEY1的中断信息
	
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority=1;
	
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1;
	
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
	
	NVIC_Init(&NVIC_InitStructure);	
	
	NVIC_InitStructure.NVIC_IRQChannel=KEY2_INT_EXTI_IRQ;//配置KEY1的中断信息
	
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority=1;
	
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1;
	
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
	
	NVIC_Init(&NVIC_InitStructure);	

}	
 /**
  * @brief  初始化KEY的中断IO
  * @param  无
  * @retval 无
  */
	
void KEY_INT_GPIO_Config(void)
{
		/*定义一个EXTI_InitTypeDef类型的结构体*/		
	   EXTI_InitTypeDef EXTI_Initstructure;
	
			/*开启相关的复用功能AFIO外设时钟*/
		RCC_APB2PeriphClockCmd(GPIO_AFIO_CLK, ENABLE);
	  
	  NVIC_Configuration();//配置中断控制器
	
	
	  /*下面根据EXTI_InitTypeDef结构体设置相关内容*/
	/*KEY1的外部中断基础设置*/
			/*配置KEY1对应EXTI1的输入线，告知端口port组别和具体引脚pin编号*/
    GPIO_EXTILineConfig(KEY1_INT_EXTI_PORTSOURCE,KEY1_INT_EXTI_PINSOURCE);
	
		EXTI_Initstructure.EXTI_Line=KEY1_INT_EXTI_LINE;  //1、选择中断输入线  
		EXTI_Initstructure.EXTI_Mode=EXTI_Mode_Interrupt; //2、选择中断模式--中断来源  
		EXTI_Initstructure.EXTI_Trigger=EXTI_Trigger_Falling; //3、设置外部中断触发的模式--下降沿 
		EXTI_Initstructure.EXTI_LineCmd=ENABLE;      //4、开启屏蔽寄存器，打通硬件触发通道 
	  EXTI_Init(&EXTI_Initstructure);             //5、设置生效
	
		/*KEY2的外部中断基础设置*/		
		/*配置KEY2对应EXTI1的输入线，告知端口port组别和具体引脚pin编号*/
    GPIO_EXTILineConfig(KEY2_INT_EXTI_PORTSOURCE,KEY2_INT_EXTI_PINSOURCE);
		
		EXTI_Initstructure.EXTI_Line=KEY2_INT_EXTI_LINE;  //1、选择中断输入线  ，KEY2 只有这个和KEY1不一样，其余相同
	 //下面设置内容可以不重复
		EXTI_Initstructure.EXTI_Mode=EXTI_Mode_Interrupt; //2、选择中断模式--中断来源  
		EXTI_Initstructure.EXTI_Trigger=EXTI_Trigger_Falling; //3、设置外部中断触发的模式--下降沿 
		EXTI_Initstructure.EXTI_LineCmd=ENABLE;      //4、开启屏蔽寄存器，打通硬件触发通道 
	  EXTI_Init(&EXTI_Initstructure);             //5、设置生效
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


