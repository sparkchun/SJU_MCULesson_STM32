/**
  ******************************************************************************
  * @file    bsp_DHT11.c
  * @author  SPARK STUDIO
  * @version V1.0
  * @date    2024-09-xx
  * @brief   HDT11应用函数接口
  ******************************************************************************
  * @attention
  *
  * 实验平台:星源 SJU_MCULesson_STM32 开发板 
  * 论坛    :https://gitee.com/sparkstudiosju/SJU_MCULesson_STM32
  *  
  *
  ******************************************************************************
  */
  
#include "bsp_DHT11.h"   
#include "systick.h"


// 定义系统时钟频率（72MHz）
#define SYSTEM_CORE_CLOCK  72000000UL

// 定义超时时间（90?s）对应的时钟周期数
#define TIMEOUT_90s_TICKS      (90 * (SYSTEM_CORE_CLOCK / 1000000))

// 检测是否超时
uint8_t Check_Timeout(uint32_t start_ticks) {
    uint32_t current_ticks = SysTick_GetValue();
    uint32_t elapsed_ticks;

    if (current_ticks <= start_ticks) {
        elapsed_ticks = start_ticks - current_ticks;  // 计数器递减
    } else {
        elapsed_ticks = (0x00FFFFFF - current_ticks) + start_ticks;  // 计数器重装载
    }

    // 检查是否超时
    return (elapsed_ticks >= TIMEOUT_TICKS);
}

 /**
  * @brief  初始化控DHT11的IO
  * @param  无
  * @retval 无
  */
 

/**
  * @brief  DHT11块用到的延时函数单位微妙us
  * @param  delay_num :延时数 （72M系统时钟，while函数 示波器测量延时时间 =420ns+ (delay_num-1) * 130ns ）
  * @retval None
  */
void DHT11_delay(unsigned int delay_num)
{
  while(delay_num--);   
}


/*学习板中连接至PA15，具有JTAG功能，初始化时需要屏蔽JTAG功能，开启普通IO工作*/

void DHT11_GPIO_Config(void)
{			
	
		/*定义一个GPIO_InitTypeDef类型的结构体*/
		GPIO_InitTypeDef GPIO_InitStructure;

	
//	//打开GPIO口时钟和总线复用功能时钟，先打开复用才能修改是否停用复用功能
//		RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA | RCC_APB2Periph_AFIO,ENABLE);
//	
//		//关闭JTAG，使能SWD
//		GPIO_PinRemapConfig(GPIO_Remap_SWJ_JTAGDisable,ENABLE);
	
		/*开启LED相关的GPIO外设时钟*/
		RCC_APB2PeriphClockCmd(DHT11_GPIO_CLK, ENABLE);
	
		/*选择要控制的GPIO引脚*/
		GPIO_InitStructure.GPIO_Pin = DHT11_GPIO_PIN;	

		/*设置引脚模式为通用推挽输出*/
		GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_OD;   

		/*设置引脚速率为50MHz */   
		GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz; 

		/*调用库函数，初始化GPIO*/
		GPIO_Init(DHT11_GPIO_PORT, &GPIO_InitStructure);	
		
		/*关掉外设*/
		GPIO_SetBits(DHT11_GPIO_PORT, DHT11_GPIO_PIN); // 拉高引脚
}

void GPIO_Set_Pin_Output(void) {
		// 设置 PA11 为输出模式
//		GPIOA->CRH &= ~(GPIO_CRH_MODE11 | GPIO_CRH_CNF11); // 清除相关位
//		GPIOA->CRH |= (GPIO_CRH_MODE11_0); // 设置为开漏输出
//    GPIOA->CRH |= GPIO_CRH_CNF11_0; // 设置为开漏输出模式
			GPIO_InitTypeDef GPIO_InitStructure;

		/*选择要控制的GPIO引脚*/
		GPIO_InitStructure.GPIO_Pin = DHT11_GPIO_PIN;	
	//	GPIOA->ODR |= (1 << 11); // 设置 PA15 高电平
			GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;   

		/*设置引脚速率为50MHz */   
		GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz; 

		/*调用库函数，初始化GPIO*/
		GPIO_Init(DHT11_GPIO_PORT, &GPIO_InitStructure);	
}

void GPIO_Set_Pin_Input(void) {
		// 设置 PA11 为输入模式
//		GPIOA->CRH &= ~(GPIO_CRH_MODE11 | GPIO_CRH_CNF11); // 清除相关位
//		GPIOA->CRH |= GPIO_CRH_CNF11_1; // 设为浮动输入
		GPIO_InitTypeDef GPIO_InitStructure;
  	GPIO_InitStructure.GPIO_Pin = DHT11_GPIO_PIN;		 
		GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;   
		GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz; 
		/*调用库函数，初始化GPIO*/
		GPIO_Init(DHT11_GPIO_PORT, &GPIO_InitStructure);	
}

static void DHT11_Start(void) {
		GPIO_Set_Pin_Output(); // 设置为输出
		GPIO_ResetBits(DHT11_GPIO_PORT, DHT11_GPIO_PIN); // 拉低引脚	
		SysTick_Delay_ms(20);
	   //DHT11_delay(65000); DHT11_delay(65000);DHT11_delay(50000);DHT11_delay(50000);// 保持 约19ms  
		GPIO_SetBits(DHT11_GPIO_PORT, DHT11_GPIO_PIN); // 拉高引脚
		//DHT11_delay(300); // 等待约38us//
}
extern uint8_t HardError_Flag;
//DHT11响应时，先拉低再拉高，然后出数据，数据以低电平起始
static uint8_t DHT11_Check_Response(void) {

		uint32_t start_ticks;
		GPIO_Set_Pin_Input();// 切换为输入模式	

		while(GPIO_ReadInputDataBit(DHT11_GPIO_PORT, DHT11_GPIO_PIN)); // 等待 DHT11 的1-0响应，被DHT11拉低
		while(!GPIO_ReadInputDataBit(DHT11_GPIO_PORT, DHT11_GPIO_PIN)); // 总线被DHT11拉低，拉低后直到重新被拉高
	    while(GPIO_ReadInputDataBit(DHT11_GPIO_PORT, DHT11_GPIO_PIN)); // 等待 DHT11 的拉高结束，后续输出数据，以拉低开始
		SystemInit();
		start_ticks = SysTick_GetValue();
		for(;;)
		{			
			if(GPIO_ReadInputDataBit(DHT11_GPIO_PORT, DHT11_GPIO_PIN)==0)//1->0 被DHT11拉低
			{
				break;
			}
			 // 检测是否超时
			if (Check_Timeout(start_ticks)) {
				HardError_Flag=1;
				return 1;  // 超时退出循环
			}
		}
		return 0;
}

static uint8_t DHT11_Read_Bit(void) {
    uint8_t bit = 0;	
		GPIO_Set_Pin_Input();
		while (!GPIO_ReadInputDataBit(DHT11_GPIO_PORT, DHT11_GPIO_PIN)); // 等待高电平
		//DHT11_delay(350); // 等待约30us
		SysTick_Delay_us(30);		
		if(GPIO_ReadInputDataBit(DHT11_GPIO_PORT, DHT11_GPIO_PIN)) {
				bit = 1; // 读取高电平
		}
		while(GPIO_ReadInputDataBit(DHT11_GPIO_PORT, DHT11_GPIO_PIN)); // 等待低电平
		return bit;
}

DHT11_Data DHT11_Read(void) 
{
    DHT11_Data REC_Data;
    uint8_t bytes[5] = {0};
		uint8_t i;
		
    DHT11_Start(); // 发起读取
    DHT11_Check_Response(); // 检查响应

    // 读取 40 位数据
    for(i = 0; i < 40; i++) 
		{
        bytes[i / 8] <<= 1; // 每次左移一位
        bytes[i / 8] |= DHT11_Read_Bit(); // 读取每一位
    }
		REC_Data.recdata[0]=bytes[0];
		REC_Data.recdata[1]=bytes[1];
		REC_Data.recdata[2]=bytes[2];
		REC_Data.recdata[3]=bytes[3];
		REC_Data.sum=bytes[0]+bytes[1]+bytes[2]+bytes[3];
		REC_Data.check=bytes[4];
    // 计算温度和湿度
    REC_Data.humidity = bytes[0]; // 湿度
    REC_Data.temperature = bytes[2]; // 温度

    return REC_Data;
}






/*********************************************END OF FILE**********************/
