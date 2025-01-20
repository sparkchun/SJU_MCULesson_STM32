/**实验平台:EKB_SJU_STM32 学习板板 
 */ 
	
#include "stm32f10x.h"
#include "bsp_led.h"
#include "bsp_key.h" 
#include "bsp_Buzzer.h"   
#include "bsp_gpio_ws2812b.h"
#include "bsp_usart.h"
#include "bsp_lra.h"   
#include "bsp_Seg7_HC595.h"
#include "bsp_DHT11.h"   
#include "bsp_DS18B20.h" 
#include "bsp_ec11.h"  
#include "systick.h"


uint8_t SysTick_1ms_flag; 

void Delay(__IO uint32_t nCount)	 //简单的延时函数
{
	for(; nCount != 0; nCount--);
}

void Delayms(unsigned int delay_num)
{
  while(delay_num--);   
}

/**
 * @brief LED灯测试函数
 * @details 控制LED4、LED5、LED6和LED7的亮灭状态
 */
void Test_LED(void)
{
    // LED4和LED6亮，LED5和LED7灭
    LED4_ON; // LED4亮
		LED5_OFF;// LED5灭
    LED6_ON; // LED6亮
		LED7_OFF;// LED7灭
	
    Delay(0x5FFFFF);
    
		// LED4和LED6灭，LED5和LED7亮
		LED4_OFF;// LED5灭
		LED5_ON; // LED4亮
		LED6_OFF;// LED7灭
		LED7_ON; // LED6亮
		 
    Delay(0x5FFFFF);
}


/**
 * @brief 蜂鸣器测试函数
 * @details 当前为空函数，待实现
 */
void Test_Buzzer(void)
{
    LRA_ON;  // 开启LRA
    Delay(0x0FFFFF);
    LRA_OFF; // 关闭LRA
    Delay(0x0FFFFF);
}

/**
 * @brief 蜂鸣器测试函数
 * @details 控制蜂鸣器的开启和关闭
 */
void Test_LRA(void)
{ 
    Buzzer_ON;  // 响
    Delay(0x0FFFFF);
    Buzzer_OFF; // 不响
    Delay(0x0FFFFF);
}


/**
 * @brief 七段数码管测试函数
 * @details 循环显示0-10的数字
 */
void Test_7seg(void)
{
    char i;
    for(i = 0; i < 11; i++)
    {
        SendChar_Seg7(i); Delay(0x1FFFFF);
    } 
}

/**
 * @brief 按键测试函数
 * @details 识别按键并提供震动和蜂鸣器反馈，同时控制七段数码管显示
 */
void Test_KEY_Simple(void)
{
    static signed char i = 0; // 用于记录当前显示的数字

    // 检测KEY1
    if(Read_Key1 == 0)
    {	
        Delay(0x05FFFF); // 消抖
        if(Read_Key1 == 0)
        {
            //按键确认按下，执行相应操作
            LRA_ON; Buzzer_ON; // 开启震动和蜂鸣器
            Delay(0x0AFFFF);
            LRA_OFF;Buzzer_OFF // 关闭震动和蜂鸣器
            if(++i > 9) i = 0; // 数字增加，超过9则归零
            SendChar_Seg7(i); // 显示当前数字
        }						
    }
    
    // 检测KEY2
    if(Read_Key2 == 0)
    {	
        Delay(0x05FFFF); // 消抖
        if(Read_Key2 == 0)
        {
            // 按键确认按下，执行相应操作
            LRA_ON; Buzzer_ON; // 开启震动和蜂鸣器
            Delay(0x0DFFFF);
            LRA_OFF; Buzzer_OFF; // 关闭震动和蜂鸣器
            if(--i < 0) i = 9; // 数字减少，小于0则设为9
            SendChar_Seg7(i); // 显示当前数字					
        }						
    }

    // 检测编码器按键
    if(Read_KeyEncoder == 0)
    {	
        Delay(0x05FFFF); // 消抖
        if(Read_KeyEncoder == 0)
        {
            // 按键确认按下，执行相应操作
            LRA_ON; Buzzer_ON; // 开启震动和蜂鸣器
            Delay(0x08FFFF);
            LRA_OFF; Buzzer_OFF;; // 关闭震动和蜂鸣器
            i = 0; SendChar_Seg7(i); Delay(0x08FFFF); // 重置显示为0
        }						
    }
}
/**
 * @brief 按键处理任务1
 * @details KEY1按下，蜂鸣器响
 */
void KEY_TASK1(void)
{
	Buzzer_ON;Delay(0xfffff);Buzzer_OFF;
}
void KEY_TASK2(void)
{
	LED4_ON;Delay(0xfffff); LED4_OFF;
}
void KEY_TASK3(void)
{
	KEY_TASK1();
	KEY_TASK2();
}
void KEY_TASK4(void)
{
	LRA_Work();
}
/**
 * @brief 按键扫描与处理
 * @details 扫描按键，返回按键识别结果，然后通过switch处理具体按键任务
 */
void Test_KEY_Process(void)
{
		switch(KEY_Scan())
		{
			case 1:KEY_TASK1();
						break;
			case 2:KEY_TASK2();	
						break;
			case 3:KEY_TASK3();
						break;
			case 4:KEY_TASK4();
						break;
			default:break;
		}
}
/**
 * @brief EC11旋转编码开关测试函数
 * @details 识别旋钮动作并对编码器脉冲数进行统计
 */
void Test_EC11(void)
{   
    signed int Encoder_read = 0;
    static signed int Encoder_count = 0;
    
    Encoder_read = Encoder_Scanf(); // 读取编码器状态
    Encoder_count += Encoder_read; // 累加编码器计数
    
    if(Encoder_read != 0)
    {   
        printf("Encoder dir= %d;Count=%d \n", Encoder_read, Encoder_count);
				SendChar_Seg7(Encoder_count);
    }
    Delayms(600);
}


/**
 * @brief W2812B三色LED测试函数
 * @details 展示W2812B三种颜色循环
 */
void Test_W2812B(void)
{
    ws281x_sendOne(0x001122);  ws2811_Reset(); Delay(0x1fFFFF); // 发送蓝色
    ws281x_sendOne(0x00110);   ws2811_Reset(); Delay(0x1fFFFF); // 发送绿色
    ws281x_sendOne(0x220000);  ws2811_Reset(); Delay(0x1fFFFF); // 发送红色
    ws2811_OFF_ONE(); ws2811_Reset(); // 关闭LED并发送RESET码
    Delay(0x1fFFFF);
}


/**
 * @brief 温度传感器测试函数
 * @details 读取DHT11和DS18B20的温度数据并通过UART上传
 */
void Test_1_Wire(void)
{		
		DHT11_Data dht11_data ;
		float TH_ds18b20;	
    Delay(0x5FFFFF); Delay(0x5FFFFF); Delay(0x5FFFFF); // 读取DHT11间隔需2ms以上	
    dht11_data = DHT11_Read(); // 读取DHT11温湿度数据
    printf("DTH11: H=%.1f%% T=%.1f , DATA=%d %d %d %d sum=%d check=%d\n", dht11_data.humidity, dht11_data.temperature,dht11_data.recdata[0], dht11_data.recdata[1], dht11_data.recdata[2], dht11_data.recdata[3],	 dht11_data.sum, dht11_data.check);
    TH_ds18b20 = DS18B20_ReadTemperature(); // 读取DS18B20温度数据
    printf("DS18B20  T= %.1f \n", TH_ds18b20);
 
}


void LED_FLASH_SysTick_delay(void)
{
	LED4_ON;
	Delay_us_SysTick(10);
	LED4_OFF;
	Delay_us_SysTick(10);
}
 
void LED_FLASH_SysyTick_INT(void)
{
	if(SysTick_1ms_flag==1) LED4_ON;
	else if(SysTick_1ms_flag==2) LED4_OFF;
	
}

/*硬件初始化 */
void HardWare_Init(void)
{
	
		LED_GPIO_Config();	//LED灯端口初始化

		KEY_GPIO_Config();	//按键端口初始化

		Buzzer_GPIO_Config();//蜂鸣器端口初始化

 		LRA_GPIO_Config();//线性马达端口初始化

 		Seg7_GPIO_Config(); //数码管驱动芯片74HC595控制端口初始化
	
		SysTick_Int_1msConfig();//systick定时器中断 初始化
//	
  	USART_Config();//USART1端口初始化   	
//	
   	Encoder_GPIO_Config(); 		
//	
		ws2811_init();	 //w2812彩灯端口初始化
		ws2811_Reset(); //w2812彩灯端口初始化
		ws2811_OFF_ONE();//w2812彩灯端口初始化	

		DHT11_GPIO_Config();
		DS18B20_GPIO_Config();
}	

int main(void)
{	
	uint8_t i=0,k;
	HardWare_Init(); 		
	Delay(0x5FFFFF);Delay(0x5FFFFF);   
	Usart_SendString(USART1,"BOOT OK!\n");//启动，串口输出信息 
	printf("Print from 'printf '.\n"); 
	//SendString_Seg7("01234567890ABCDEFHLNU0-",20);//数码管轮流显示各个字符
	SendString_Seg7("01234567890ABCDEFHLNU0-",10);//数码管轮流显示各个字符
//	//SendString_Seg7("0 1 2 3 4 5 6 7 8 9 0 a b c d e f h l n u o - . ",20);
 	k='3';
////	for(i=0;i<10;i++)
////	{
////				displayCharacter(k+i);
////				Delay_ms_SysTick(1000);
////	}
 	 //displayCharacter(k+1);displayCharacter(k+2);displayCharacter(k+3);displayCharacter(k+4);
	displayString("0123");
	while (1)
	{	 
		 displayScrollString("HELLOWORD",300);Delay_ms_SysTick(1000);
		  // debugCharacter('0',1);Delay_ms_SysTick(1000);
 		 //  testFontData(500);
//				rainbowCycle(30);    
//			Test_LED();        // 测试LED灯 
//			Test_Buzzer();  	 // 蜂鸣器测试
//			Test_LRA();        // 测试线性马达
//			Test_7seg();       // 测试七段数码管
//			LRA_Work();        //线性马达工作测试
//			Test_W2812B();     // 测试W2812B LED
//			RGB_Breath();      //W2812B LED呼吸灯效果测试
// 			  Test_1_Wire();     // 测试温度传感器,由UART口输出温湿度信息
		
	//	LED_FLASH_SysTick_delay();两个二选一
//		LED_FLASH_SysyTick_INT();
			//输入读取测试
		  // Test_KEY_Process();// 测试按键，不与其他测试项目同时运行
			//Test_KEY();        // 测试按键，不与其他测试项目同时运行
			//KEY_Process();  	//按键测试，不与其他测试项目同时运行
			//Test_EC11();       // 测试旋转编码器，不与其他测试项目同时运行
	}
}

