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

void Delay(__IO uint32_t nCount)	 //简单的延时函数
{
	for(; nCount != 0; nCount--);
}

void HardWare_Init(void)
{
	/* LED 端口初始化 */
	 LED_GPIO_Config();	//LED灯端口初始化
	 KEY_GPIO_Config();	//按键端口初始化
	 Buzzer_GPIO_Config();//蜂鸣器端口初始化
	 LRA_GPIO_Config();//线性马达端口初始化
   ws2811_init();	 //w2812彩灯端口初始化
	 ws2811_Reset(); //w2812彩灯端口初始化
   ws2811_OFF_ONE();
	 HC595_GPIO_Config(); //数码管驱动芯片74HC595控制端口初始化
   USART_Config();//USART1端口初始化   
	 DHT11_GPIO_Config();
	 DS18B20_GPIO_Config();
   Encoder_GPIO_Config();
}	

int main(void)
{	
	signed char Encoder_read=0;
	signed Encoder_count=0;
	DHT11_Data dht11_data ;
	float TH_ds18b20;
	HardWare_Init();//GPIO_ResetBits(DHT11_GPIO_PORT, DHT11_GPIO_PIN); // 拉低引脚		
	Delay(0x5FFFFF);Delay(0x5FFFFF);
 	dht11_data= DHT11_Read(); // 读取温湿度数据
	Usart_SendString(USART1,"BOOT OK!\n");//启动，串口输出信息
	 //Seg7Module_SendByte('h');
	Seg7Module_SendByte('-');
	 //Delay(0x1FFFFF);Delay(0x1FFFFF);Delay(0x1FFFFF);Delay(0x1FFFFF);
	GPIO_Set_Pin_Output();
	while (1)
	{	
//	GPIO_ResetBits(LED4_6_GPIO_PORT,LED4_GPIO_PIN);	// 亮
//		Encoder_read= (signed int)Encoder_Scanf();
//		Encoder_count+=Encoder_read;
//	  if(Encoder_read!=0)
//		{	printf("Encoder dir= %d;Count=%d \n",Encoder_read,Encoder_count);LRA_Work();}
//   // Delay(0x5FF);
//		GPIO_SetBits(LED4_6_GPIO_PORT,LED4_GPIO_PIN);	// 灭
////		led灯实例
//		GPIO_ResetBits(LED4_6_GPIO_PORT,LED4_GPIO_PIN);	// 亮
//		GPIO_ResetBits(LED4_6_GPIO_PORT,LED6_GPIO_PIN);	// 亮
//		GPIO_SetBits(LED4_6_GPIO_PORT,LED5_GPIO_PIN);	// 灭
// 		GPIO_SetBits(LED7_GPIO_PORT,LED7_GPIO_PIN);  // 灭
//			 
//		//	GPIO_SetBits(GPIOA,GPIO_Pin_11);	// 灭
// 		Delay(0x5FFFFF);
//		GPIO_SetBits(LED4_6_GPIO_PORT,LED4_GPIO_PIN);	// 灭
//		GPIO_SetBits(LED4_6_GPIO_PORT,LED6_GPIO_PIN);	// 灭
//		GPIO_ResetBits(LED4_6_GPIO_PORT,LED5_GPIO_PIN);	// 亮
// 		GPIO_ResetBits(LED7_GPIO_PORT,LED7_GPIO_PIN);  // 亮
//		//			GPIO_ResetBits(GPIOA,GPIO_Pin_11);  // 灭
// 		Delay(0x5FFFFF);

		//按键识别案例：按键识 别与震动\蜂鸣器反馈
//      if(GPIO_ReadInputDataBit(KEY1_GPIO_PORT,KEY1_GPIO_PIN)==0)
//			{	
//					Delay(0x05FFFF);
//					if(GPIO_ReadInputDataBit(KEY1_GPIO_PORT,KEY1_GPIO_PIN)==0)
//					{
//							LRA_ON;GPIO_SetBits(Buzzer_GPIO_PORT,Buzzer_GPIO_PIN);
//							Delay(0x0AFFFF);
//							LRA_OFF;GPIO_ResetBits(Buzzer_GPIO_PORT,Buzzer_GPIO_PIN);					 
//					}						
//			}
//			
//			 if(GPIO_ReadInputDataBit(KEY2_GPIO_PORT,KEY2_GPIO_PIN)==0)
//			{	
//					Delay(0x05FFFF);
//					if(GPIO_ReadInputDataBit(KEY2_GPIO_PORT,KEY2_GPIO_PIN)==0)
//					{
//							LRA_ON;GPIO_SetBits(Buzzer_GPIO_PORT,Buzzer_GPIO_PIN);
//							Delay(0x0DFFFF);
//							LRA_OFF;	GPIO_ResetBits(Buzzer_GPIO_PORT,Buzzer_GPIO_PIN);								 
//					}						
//			}
//			if(GPIO_ReadInputDataBit(KEY_Encoder_GPIO_PORT,KEY_Encoder_GPIO_PIN)==0)
//			{	
//					Delay(0x05FFFF);
//					if(GPIO_ReadInputDataBit(KEY_Encoder_GPIO_PORT,KEY_Encoder_GPIO_PIN)==0)
//					{
//							LRA_ON;GPIO_SetBits(Buzzer_GPIO_PORT,Buzzer_GPIO_PIN);
//							Delay(0x08FFFF);
//							LRA_OFF;GPIO_ResetBits(Buzzer_GPIO_PORT,Buzzer_GPIO_PIN);	
//					}						
//			}
//			
//		//线性马达LRA震动案例:识别旋转方向和总脉冲数量
//		LRA_ON;
//		Delay(0x0FFFFF);
//		LRA_OFF;
//   	Delay(0x0FFFFF);
////	Usart_SendString(USART1,"da!\n");
////	Delay(0x0FFFFF);


	//	W2812B三色循环案例
//		ws281x_sendOne(0x001122);  ws2811_Reset();Delay(0x1fFFFF);
//		ws281x_sendOne(0x00110);   ws2811_Reset();Delay(0x1fFFFF);
//		ws281x_sendOne(0x220000);  ws2811_Reset();Delay(0x1fFFFF);
//		ws2811_OFF_ONE();ws2811_Reset();        //发送RESET码
//		Delay(0x1fFFFF);

//		//传感器SHT11和DS18B20：温度读取与上传UART案例
//		Delay(0x5FFFFF);Delay(0x5FFFFF);Delay(0x5FFFFF); //读取DHT11间隔需2ms以上
//		dht11_data= DHT11_Read(); // 读取温湿度数据
//		printf("DTH11: %f %f DATA=%d %d %d %d sum=%d check=%d\n",dht11_data.humidity,dht11_data.temperature,dht11_data.recdata[0],dht11_data.recdata[1],dht11_data.recdata[2],dht11_data.recdata[3],dht11_data.sum,dht11_data.check);
//    Delay(0x3FFFFF);
//		TH_ds18b20=DS18B20_ReadTemperature();
//		printf("DS18B20temperature= %f \n",TH_ds18b20);

  }
}



