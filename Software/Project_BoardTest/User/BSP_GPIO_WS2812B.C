/*******************************************************************************
  * @file  HDL_WS2812B.c
  * @author  sparkstudio
  * @version  V1.0
  * @date  09/05/2024
  ******************************************************************************/ 
#include "BSP_GPIO_WS2812B.h"

#define NUM_LEDS 1
#define MAX_BRIGHTNESS 255
#define BRIGHTNESS 0.2 // 调整亮度系数，范围0.0到1.0

uint8_t LED_Data[NUM_LEDS][3]; // Array to store RGB values for each LED

void ws2812b_setColor(uint8_t r, uint8_t g, uint8_t b, uint16_t n)
{
    LED_Data[n][0] = g* ; // WS2812B uses GRB format
    LED_Data[n][1] = r*BRIGHTNESS;
    LED_Data[n][2] = b*BRIGHTNESS;
}

uint8_t LED_Base_Color[5][5] =   
{  
    {MAX_COLOUR,0,0,0,0},/* 红 */  
    {0,MAX_COLOUR,0,0,0},/* 绿 */  
    {0,0,MAX_COLOUR,0,0},/* 蓝 */  
    {0,0,0,MAX_COLOUR,0},/* 白1 */  
    {0,0,0,0,MAX_COLOUR} /* 白2，但此例中未使用 */  
};


/**
  * @brief  初始化IO控制口
  * @param  
  * @retval None
  */
void ws2811_init(void)
{
  GPIO_InitTypeDef  GPIO_InitStructure;
 	
  RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);	//使能PA端口时钟
	
  GPIO_InitStructure.GPIO_Pin = GPIO_Pin_7;  //WS2811-->PA.0 端口配置
  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;  //推挽输出
  GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz; //IO口速度为50MHz
  GPIO_Init(GPIOA, &GPIO_InitStructure);	 //根据设定参数初始化GPIOA.0
  GPIO_ResetBits(GPIOA,GPIO_Pin_7);	 //PA.0 输出低电平	
}


/**
  * @brief  ws281x模块用到的延时函数
  * @param  delay_num :延时数 （72M系统时钟，示波器测量延时时间 =420ns+ (delay_num-1) * 130ns ）
  * @retval None
  */
void ws281x_delay(unsigned int delay_num)
{
  while(delay_num--);   
}
/**
  * @brief  根据WS281x芯片时序图编写的发送0码，1码RESET码的函数
  * @param  
  * @retval None
  */
void ws281x_sendLow(void)   //发送0码
{
   WS2812B_HIGH; WS2812B_HIGH;WS2812B_HIGH;//约0.250ns
   WS2812B_LOW; //约0.250ns
   ws281x_delay(2); //420+260=680
}

void ws281x_sendHigh(void)   //发送1码
{
  WS2812B_HIGH;
  ws281x_delay(2);
  WS2812B_LOW;WS2812B_LOW;WS2812B_LOW;
//  ws281x_delay(1);
}

void ws2811_Reset(void)        //发送RESET码
{ 
  WS2812B_LOW; 
  ws281x_delay(1200);  
  
}



/**
  * @brief  发送点亮一个灯的数据（即24bit）
  * @param  dat：颜色的24位编码
  * @retval None
  */
void ws281x_sendOne(uint32_t dat)   
{
  int8_t i;
  unsigned char byte;
  for(i = 0; i <24; i++)
  {
    byte = dat & (0x800000>>i);  //位操作，读取dat数据的从高位开始数，第i位,高位在前
    if(byte == 0)
    {
      ws281x_sendLow();
    }
    else
    {
      ws281x_sendHigh();
    }
  }
}

void ws2811_OFF_ONE(void)        //灭灯
{  
  ws281x_sendOne(0);
}

/**
  * @brief  发送点亮一个灯的数据（即24bit）
  * @param  dat：颜色的24位编码
  * @retval None
  */
void ws281x_sendOneRGB(uint8_t r,uint8_t g,uint8_t b)   
{
  int8_t i,j;
	uint8_t rgb[3];
  unsigned char byte;
	rgb[0]=r;rgb[1]=g;rgb[2]=b;
	for(j = 0; j <3; j++)
	{		
		for(i= 0; i <8; i++)
		{
			byte = rgb[j] &(0x80>>i);  //位操作，读取dat数据的第i位			
			if(byte == 0)
			{
				ws281x_sendLow();				
			}
			else
			{
				ws281x_sendHigh();
			}
		}
	}
}

void ws2812b_show(void)
{
	uint16_t i;
  for (i = 0; i < NUM_LEDS; i++)
  {
      ws281x_sendOneRGB(LED_Data[i][0], LED_Data[i][1], LED_Data[i][2]);
  }
}

/**
 * @brief 生成WS2812B LED的彩虹循环效果。
 * 
 * 该函数在WS2812B LED上循环显示彩虹的所有颜色。
 * 它通过颜色轮的5个循环迭代，更新条带中每个LED的颜色。
 * 每个LED的颜色由其在颜色轮上的位置决定，该位置基于当前迭代和LED的总数计算。
 * 
 * @param wait 每次颜色更新之间的延迟时间（毫秒）。
 */
void rainbowCycle(uint8_t wait)
{
    uint16_t i, j;

    for (j = 0; j < 256 * 5; j++) // 5 cycles of all colors on the wheel
    {
        for (i = 0; i < NUM_LEDS; i++)
        {
            uint16_t wheelPos = (i * 256 / NUM_LEDS + j) & 255;
            if (wheelPos < 85)
            {
                ws2812b_setColor(wheelPos * 3, 255 - wheelPos * 3, 0, i);
            }
            else if (wheelPos < 170)
            {
                wheelPos -= 85;
                ws2812b_setColor(255 - wheelPos * 3, 0, wheelPos * 3, i);
            }
            else
            {
                wheelPos -= 170;
                ws2812b_setColor(0, wheelPos * 3, 255 - wheelPos * 3, i);
            }
        }
        ws2812b_show();
        Delay_ms_SysTick(200);
    }
}


/**
  * @brief  呼吸灯效果演示
  * @param   
  * @retval None
**/
void RGB_Breath(void)  
{  
    int16_t i, j, k;  
    uint8_t Rdata, Gdata, Bdata;  
    double rate;  
    for (j = 0; j < 1; j++) // 循环四种颜色  
    {  
        // 吸气过程  
        for (k = 0; k < 100; k++)  
        {  
            rate =  ((double)k / (double)255);  
            Rdata = LED_Base_Color[j][0] * rate;  
            Gdata = LED_Base_Color[j][1] * rate;  
            Bdata = LED_Base_Color[j][2] * rate;  
            for(i = 0; i < 1; i++)  
            {  
                ws281x_sendOneRGB(Rdata, Gdata, Bdata);  
            }  
            ws281x_delay(60000); ws281x_delay(60000); ws281x_delay(60000); ws281x_delay(60000);  //一个60000约7.8ms
        } 
         // 呼气过程 				
				 for (k = 100; k >0; k--)  
        {  
            rate =  ((double)k / (double)255);  
            Rdata = LED_Base_Color[j][0] * rate;  
            Gdata = LED_Base_Color[j][1] * rate;  
            Bdata = LED_Base_Color[j][2] * rate;  
            for(i = 0; i < 1; i++)  
            {  
                ws281x_sendOneRGB(Rdata, Gdata, Bdata);  
            }  
            ws281x_delay(60000); ws281x_delay(60000); ws281x_delay(60000); ws281x_delay(60000);  
        }
    }  
}

 
