/**
  ******************************************************************************
  * @file    bsp_EC11.c
  * @author  cc
  * @version V1.0
  * @date    2024-09-01
  * @brief  EC11旋转编码开关     应用函数接口
  ******************************************************************************
  * @attention
  *
  * 实验平台:EKB_SJU_STM32 学习板 
  * 论坛     
  * 淘宝    : 
  *
  ******************************************************************************
  */
  
#include "bsp_ec11.h"   

 /**
  * @brief  初始化Encoder的IO
  * @param  无
  * @retval 无
  */
void Encoder_GPIO_Config(void)
{		
	
		/*定义一个GPIO_InitTypeDef类型的结构体*/
		GPIO_InitTypeDef GPIO_InitStructure;	

		/*开启LED相关的GPIO外设时钟*/
		RCC_APB2PeriphClockCmd( Encoder_GPIO_CLK, ENABLE);
	
		/*选择要控制的GPIO引脚*/
		GPIO_InitStructure.GPIO_Pin = Encoder_A_GPIO_PIN|Encoder_B_GPIO_PIN|Encoder_KEY_GPIO_PIN;	

		/*设置引脚模式为通用上拉输入*/
		GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;   

		/*设置引脚速率为50MHz */   
		GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz; 

		/*调用库函数，初始化GPIO*/
		GPIO_Init(Encoder_GPIO_PORT, &GPIO_InitStructure);	
		
		/*关掉外设*/

}

/**
  * @brief  延时函数
  * @param  delay_num :延时数 （72M系统时钟，示波器测量延时时间 =420ns+ (delay_num-1) * 130ns ）
  * @retval None
  */
void EC11_delay(unsigned int delay_num)
{
  while(delay_num--);   
}

/******************************************************************
 * 函 数 名 称：Encoder_Scanf
 * 函 数 说 明：判断旋转编码器是否有往哪一个方向旋转
 * 函 数 形 参：无
 * 函 数 返 回：1=正转 2=反转
 * 作       者：LC
 * 备       注：哪一边正转哪一边反转不需要太在意，你说的算
******************************************************************/
int Encoder_Scanf_debug(void)
{
    static  unsigned char   EC11_A_Last = 1;    //EC11的A引脚上一次的状态 （A相）
    static  unsigned char   EC11_B_Last = 1;     //EC11的B引脚上一次的状态（B相）
    signed char ScanResult = 0;
	  uint8_t EC11_A_StateNow,EC11_B_StateNow;
    //当A发生跳变时采集B当前的状态，并将B与上一次的状态进行对比。
	  EC11_A_StateNow=GET_Encoder_A_STATE;EC11_B_StateNow=GET_Encoder_B_STATE;
    if(EC11_A_StateNow !=EC11_A_Last)
    {           //若A 0->1 时，B 1->0 正转；若A 1->0 时，B 0->1 正转；
                //若A 0->1 时，B 0->1 反转；若A 1->0 时，B 1->0 反转
        if(EC11_A_Last == 1)     //EC11_A和上一次状态相比，为上升沿
        {
            //EC11_B和上一次状态相比，为下降沿
            if(EC11_B_StateNow == 0)
                ScanResult = 1;  //正转
             //EC11_B和上一次状态相比，为上升沿
          else  if(EC11_B_StateNow == 0)
//                ScanResult = -1; //反转   
						EC11_A_Last=0;
        }
        else EC11_A_Last = 0;   //更新编码器上一个状态暂存变量        
//				if(EC11_A_Last == 1)     //EC11_A和上一次状态相比，下降沿
//        {
//            //EC11_B和上一次状态相比，为下降沿
//            if(GET_Encoder_B_STATE == 0)
//                ScanResult = 1;  //正转
//             //EC11_B和上一次状态相比，为上升沿
//            if(GET_Encoder_B_STATE == 1)
//                ScanResult = -1; //反转   
//						EC11_A_Last=0;
//        }
//        else EC11_A_Last = 1;   //更新编码器上一个状态暂存变量        
        return ScanResult;               //返回值的取值：   0：无动作； 1：正转；  2：反转；
    }
		EC11_A_Last=EC11_A_StateNow;
    return 0;
}

int Encoder_Scanf(void)
{
    static  unsigned char   EC11_A_Last = 1;    //EC11的A引脚上一次的状态 （A相）
    static  unsigned char   EC11_B_Last = 1;     //EC11的B引脚上一次的状态（B相）
    signed char ScanResult = 0;
	  uint8_t EC11_A_StateNow,EC11_B_StateNow;
//   
	  EC11_A_StateNow=GET_Encoder_A_STATE;EC11_B_StateNow=GET_Encoder_B_STATE;
	 //以A相为基准，如果A相电平发生跳变，B相电平不变，在A当前为0时，B前后为1--正转，否则-反转，则
	  if((EC11_A_Last!=EC11_A_StateNow) && EC11_B_StateNow==EC11_B_Last)
		{
			if(EC11_A_StateNow==0)
			{	if(EC11_B_StateNow==1)ScanResult = 1;
				else ScanResult = -1;
			}
			else ScanResult=0;
		}		
		else ScanResult=0;
		
//		 //如果以B相为基准，如果B相电平发生跳变，A相电平不变，在B当前为0时，A前后为1--正转，否则-反转，则	
//	  if((EC11_B_Last!=EC11_B_StateNow) && EC11_A_StateNow==EC11_A_Last)
//		{
//			if(EC11_B_StateNow==0)
//			{	if(EC11_A_StateNow==0)ScanResult = 1;
//				else ScanResult = -1;
//			}
//			else ScanResult=0;
//		}		
//		else ScanResult=0;
		
		
    EC11_A_Last=EC11_A_StateNow;
		EC11_B_Last=EC11_B_StateNow;
		
    return ScanResult;               //返回值的取值：   0：无动作； 1：正转；  2：反转；
   
	
}
/******************************************************************
 * 函 数 名 Encoder_KEY_Scanf
 * 函 数 说 明：判断编码器是否被按下
 * 函 数 形 参：无
 * 函 数 返 回：0=没有被按下  1=被按下
 * 作       者：LC
 * 备       注：请注意消抖
******************************************************************/
unsigned char Encoder_KEY_Scanf(void)
{
    //没有按下
//	if( GET_Encoder_KEY_STATE == Bit_SET )
//	{
//			delay_ms(100);//消抖
//			return 0;
//	}
//	else//按下
//	{
//			delay_ms(100);//消抖
////        printf("down\r\n");
//			return 1;
//	}
}

/******************************************************************
 * 函 数 名 称：Encoder_Rotation_left
 * 函 数 说 明：左旋转服务函数。当编码器左转时，需要执行的操作
 * 函 数 形 参：无
 * 函 数 返 回：向左旋转次数
 * 作       者：LC
 * 备       注：无
******************************************************************/
int Encoder_Rotation_left(void)
{
    static int left_num = 0;//左转次数
    left_num++;
    /*  你的代码写在此处  */
   // printf("left num = %d\r\n",left_num);

    /*  你的代码写在此处  */
    return left_num;
}

/******************************************************************
 * 函 数 名 称：Encoder_Rotation_left
 * 函 数 说 明：右旋转服务函数。当编码器右转时，需要执行的操作
 * 函 数 形 参：无
 * 函 数 返 回：向右旋转次数
 * 作       者：LC
 * 备       注：无
******************************************************************/
int Encoder_Rotation_right(void)
{
    static int right_num = 0;//右转次数
    right_num++;
    /*  你的代码写在此处  */

  //  printf("right num = %d\r\n",right_num);
    /*  你的代码写在此处  */

    return right_num;
}



/*********************************************END OF FILE**********************/
