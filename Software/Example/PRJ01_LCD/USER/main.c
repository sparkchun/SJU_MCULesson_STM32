/**
  ******************************************************************************
  * @file    main.c
  * @author  SparkStudio
  * @version V1.0
  * @date    2024-09-xx
  * @brief    
  ******************************************************************************
  * @attention
  *
  * 实验平台:SJU_EKB STM32 学习板 
  * 论坛    :
  * 淘宝    : 
  *
  ******************************************************************************
  */	
#include "stm32f10x.h" 
#include "stdio.h"
#include "bsp_led.h"
#include "bsp_buzzer.h"
#include "bsp_key.h"
#include "bsp_lra.h"
#include "bsp_seg7.h"
#include "systick.h"
#include "bsp_tim.h"
#include "bsp_uart.h"
#include "bsp_adc.h"
#include "bsp_DHT11.h" 

#include "hmi_driver.h"
#include "hmi_user_uart.h"
#include "cmd_queue.h"
#include "cmd_process.h"

// 定义错误枚举,根据硬件实际情况删减
typedef enum {
    ERROR_NONE = 0x00,      // 无错误
    ERROR_DHT11 = 0x01,     // DHT11传感器故障
    ERROR_MOTOR = 0x02,     // 电机故障
    ERROR_LIGHT_SENSOR = 0x04, // 光敏电阻故障
    ERROR_OTHER = 0x08      // 其他故障
} ErrorCode;

// 定义系统状态
typedef enum {
    SYSTEM_NORMAL,  // 系统正常
    SYSTEM_ALARM    // 系统报警
} SystemState;


uint8_t HardError_Flag=0;

uint16_t systick_flag=0;

uint8_t Tim_1s_event_Flag=0; //1秒周期内事件标识。自己可以重新取名

/*************************/
/**  大彩串口屏变量  **/
uint8  cmd_buffer[CMD_MAX_SIZE];                                                     //指令缓存

/**
  * @brief  最大秒级延时函数
  * @param  nCount 延时数  
  * @retval None
**/
void Delay(__IO uint32_t nCount)	 //简单的延时函数
{
	for(; nCount != 0; nCount--);
}


/**
  * @brief  us级延时函数
  * @param  delay_num 延时数 （72M系统时钟，逻辑分析仪测量延时时间大约 =420ns+ (delay_num-1) * 130ns ）
  * @retval None
**/

void delayus(uint16_t delay_num)
{
	while(delay_num--);
}

void LED_Flash_Task1(void)
{
		LED4_OFF;
		LED5_ON;
		LED6_OFF;
		LED7_ON;
}
void LED_Flash_Task2(void)
{
		LED4_ON;
		LED5_OFF;
		LED6_ON;
		LED7_OFF;
}
/**
  * @brief  LED闪烁任务函数：LED4\LED6同步，LED5\LED7同步
  * @param  None
  * @retval None
**/
void LED_Flash(void)
{
	LED_Flash_Task1();
	Delay(0xfffff);
	LED_Flash_Task2();
	Delay(0xfffff);
}
/**
  * @brief  蜂鸣器任务函数：响一声
  * @param  None
  * @retval None
**/
void Buzzer_beep(void)
{
	BUZZER_ON;
	Delay(0xfffff);Delay(0xfffff);
	BUZZER_OFF;
	Delay(0xfffff);
}
/**
  * @brief  while(1)中循环任务函数
  * @param  None
  * @retval int
**/
void Loop_Task(void)
{
		LED_Flash();//LED灯任务
		Buzzer_beep();//蜂鸣器任务
}
/**
* @brief  按键key1处理任务:控制蜂鸣器响滴一声
  * @param  None
  * @retval None
**/
void Key1_Task()
{
	Buzzer_beep();
}
/**
* @brief  按键key2处理任务:LED闪一下
  * @param  None
  * @retval None
**/
void Key2_Task()
{
	LED_Flash();
}

/**
* @brief  按键key1、2同时按下处理任务:LED闪一下、嘀一声
  * @param  None
  * @retval None
**/
void KeyB_Task()
{
		LED_Flash();//LED灯任务
		Buzzer_beep();//蜂鸣器任务
	
}

 /**
  * @brief  按键后马达振动反馈的处理任务
  * @param  None
  * @retval None
**/
void LRA_FOR_KEY(void)
{
	LRA_ON;Delay(0x8ffff);
	LRA_OFF;
}


/**
  * @brief  按键检测处理任务
  * @param  None
  * @retval None
**/
void Loop_Task_KEY(void)
{
	switch(KeyScan())
	{
		case 0x01:LRA_FOR_KEY();Key1_Task();
			break;
		case 0x02:LRA_FOR_KEY();Key2_Task();
			break;
		case 0x03:LRA_FOR_KEY();KeyB_Task();
			break;
		default:
			break;
	}
}
/**
  * @brief  LRA线性马达测试
  * @param  None
  * @retval None
**/
void LRA_Test(void)
{
	LRA_ON;Delay(0x8ffff); 
	LRA_OFF;Delay(0xfffff); 
}


/**
  * @brief  数码管显示测试：0-9显示
  * @param  None
  * @retval None
**/
void Seg7_Test(void)
{
	uint8_t i;
	for(i=0;i<10;i++)
	{
		SendTo_595(i);
		Delay(0xfffff);
	}	 
}

/**
  * @brief  systick ms延时测试
  * @param  None
  * @retval None
**/
void LED_Flash_SystickMsDelay(void)
{
	LED4_ON;
	SysTick_Delay_us(1);
	LED4_OFF;
	SysTick_Delay_us(1);
}
void HMI_Process(void)
{
	  qsize  size = 0;   
		size = queue_find_cmd(cmd_buffer,CMD_MAX_SIZE);                              //从缓冲区中获取一条指令         

		if(size>0&&cmd_buffer[1]!=0x07)                                              //接收到指令 ，及判断是否为开机提示
		{                                                                           
			ProcessMessage((PCTRL_MSG)cmd_buffer, size);                             //指令处理  
		} 
}

/**
 * @brief 温度传感器测试函数
 * @details 读取DHT11和DS18B20的温度数据并通过UART上传
 */
void Test_1_Wire(void)
{		
		DHT11_Data dht11_data ;
		float TH_ds18b20;	
    dht11_data = DHT11_Read(); // 读取DHT11温湿度数据
    printf("DTH11: H=%.1f%% T=%.1f , DATA=%d %d %d %d sum=%d check=%d\r\n", dht11_data.humidity, dht11_data.temperature,dht11_data.recdata[0], dht11_data.recdata[1], dht11_data.recdata[2], dht11_data.recdata[3],	 dht11_data.sum, dht11_data.check);
}

/**
  * @brief  硬件初始化函数
  * @param  None
  * @retval int
**/
void HW_Init(void)
{
  		DebugUsart_Config();                // 配置调试串口
      printf("Init LED_GPIO......\r\n");
   		LED_GPIO_Config();                  // LED灯初始化
      printf("Init LED_GPIO_CONFIG Done.\r\n");
      printf("BUZZER_GPIO......\r\n");
  		BUZZER_GPIO_Config();               // 蜂鸣器初始化
      printf("BUZZER_GPIO_CONFIG Done.\r\n");
      printf("Init KEY_GPIO......\r\n");
  		KEY_GPIO_Config();                  // 按键初始化
      printf("KEY_GPIO Init Done.\r\n");
      // printf("Initializing Key Interrupt GPIO...\n");
      // KEY_INT_GPIO_Config();             // 初始化按键中断GPIO
      // printf("Initializing LRA GPIO...\n");
      // LRA_GPIO_Config();                  // 初始化LRA I/O
      // printf("Initializing 7-Segment Display GPIO...\n");
      printf("Init Timer2 ......\r\n");
      Tim_Config_NVIC_Init();             // 初始化定时器
      printf("Timer2 Initialized.\r\n");
      printf("Init ADC ......\r\n");
      ADCx_Init();                        // 初始化ADC
      printf("ADC Initialized.\r\n");
      printf("Init DHT11 GPIO ......\r\n");
      DHT11_GPIO_Config();                // 初始化DHT11传感器GPIO
      printf("DHT11 GPIO Initialized.\r\n");
}
/**
  * @brief  main函数
  * @param  None
  * @retval int
**/
int main(void)
{
	
	
  uint16_t ADCode ; //模拟电压对应的ADC值
	char buffer[100];
	HW_Init();//硬件初始化
	
	//清空串口接收缓冲区                                                          
  queue_reset();		

	while(1)
	{   
		 
    HMI_Process();  //接收串口屏数据处理                                                                    
      
    ADCode = Read_ADC_Value(); //手动查询读取ADC转换结果
      
    // 计算实际输入电压
    float voltage = ADCode * VOLTAGE_SCALE_FACTOR; // 计算电压值
		
		// 直接使用 printf 输出
    // printf("ADC Value: %u, Voltage: %.3f V\r\n", ADCode, voltage);
		Test_1_Wire();	
		SysTick_Delay_ms(1000);

	}
}



/*! 
*  \brief  消息处理流程
*  \param msg 待处理消息
*  \param size 消息长度
*/
void ProcessMessage( PCTRL_MSG msg, uint16 size )
{
    uint8 cmd_type = msg->cmd_type;                                                  //指令类型
    uint8 ctrl_msg = msg->ctrl_msg;                                                  //消息的类型
    uint8 control_type = msg->control_type;                                          //控件类型
    uint16 screen_id = PTR2U16(&msg->screen_id);                                     //画面ID
    uint16 control_id = PTR2U16(&msg->control_id);                                   //控件ID
    uint32 value = PTR2U32(msg->param);                                              //数值


    switch(cmd_type)
    {  
    case NOTIFY_TOUCH_PRESS:                                                        //触摸屏按下
    case NOTIFY_TOUCH_RELEASE:                                                      //触摸屏松开
        NotifyTouchXY(cmd_buffer[1],PTR2U16(cmd_buffer+2),PTR2U16(cmd_buffer+4)); 
        break;                                                                    
    case NOTIFY_WRITE_FLASH_OK:                                                     //写FLASH成功
        NotifyWriteFlash(1);                                                      
        break;                                                                    
    case NOTIFY_WRITE_FLASH_FAILD:                                                  //写FLASH失败
        NotifyWriteFlash(0);                                                      
        break;                                                                    
    case NOTIFY_READ_FLASH_OK:                                                      //读取FLASH成功
        NotifyReadFlash(1,cmd_buffer+2,size-6);                                     //去除帧头帧尾
        break;                                                                    
    case NOTIFY_READ_FLASH_FAILD:                                                   //读取FLASH失败
        NotifyReadFlash(0,0,0);                                                   
        break;                                                                    
    case NOTIFY_READ_RTC:                                                           //读取RTC时间
        NotifyReadRTC(cmd_buffer[2],cmd_buffer[3],cmd_buffer[4],cmd_buffer[5],cmd_buffer[6],cmd_buffer[7],cmd_buffer[8]);
        break;
    case NOTIFY_CONTROL:
        {
            if(ctrl_msg==MSG_GET_CURRENT_SCREEN)                                    //画面ID变化通知
            {
                NotifyScreen(screen_id);                                            //画面切换调动的函数
            }
            else
            {
                switch(control_type)
                {
                case kCtrlButton:                                                   //按钮控件
                    NotifyButton(screen_id,control_id,msg->param[1]);                  
                    break;                                                             
                case kCtrlText:                                                     //文本控件
                    NotifyText(screen_id,control_id,msg->param);                       
                    break;                                                             
                case kCtrlProgress:                                                 //进度条控件
                    NotifyProgress(screen_id,control_id,value);                        
                    break;                                                             
                case kCtrlSlider:                                                   //滑动条控件
                    NotifySlider(screen_id,control_id,value);                          
                    break;                                                             
                case kCtrlMeter:                                                    //仪表控件
                    NotifyMeter(screen_id,control_id,value);                           
                    break;                                                             
                case kCtrlMenu:                                                     //菜单控件
                    NotifyMenu(screen_id,control_id,msg->param[0],msg->param[1]);      
                    break;                                                              
                case kCtrlSelector:                                                 //选择控件
                    NotifySelector(screen_id,control_id,msg->param[0]);                
                    break;                                                              
                case kCtrlRTC:                                                      //倒计时控件
                    NotifyTimer(screen_id,control_id);
                    break;
                default:
                    break;
                }
            } 
            break;  
        } 
    case NOTIFY_HandShake:                                                          //握手通知                                                     
        NOTIFYHandShake();
        break;
    default:
        break;
    }
}


/*! 
*  \brief  握手通知
*/
void NOTIFYHandShake()
{
   SetButtonValue(3,2,1);
}

/*! 
*  \brief  画面切换通知
*  \details  当前画面改变时(或调用GetScreen)，执行此函数
*  \param screen_id 当前画面ID
*/
void NotifyScreen(uint16 screen_id)
{
    //TODO: 添加用户代码
}

/*! 
*  \brief  触摸坐标事件响应
*  \param press 1按下触摸屏，3松开触摸屏
*  \param x x坐标
*  \param y y坐标
*/
void NotifyTouchXY(uint8 press,uint16 x,uint16 y)
{ 
    //TODO: 添加用户代码
}


/*! 
*  \brief  更新数据
*  注意：若串口屏没有RTC 请先看下工程画面ID，对应工功能画面的编号与下面数据刷新的一致
*/ 
void UpdateUI()
{
  //TODO: 添加用户代码
}


/*! 
*  \brief  按钮控件通知
*  \details  当按钮状态改变(或调用GetControlValue)时，执行此函数
*  \param screen_id 画面ID
*  \param control_id 控件ID
*  \param state 按钮状态：0弹起，1按下
*/
void NotifyButton(uint16 screen_id, uint16 control_id, uint8  state)
{ 
  //TODO: 添加用户代码  
		
}

/*! 
*  \brief  文本控件通知
*  \details  当文本通过键盘更新(或调用GetControlValue)时，执行此函数
*  \details  文本控件的内容以字符串形式下发到MCU，如果文本控件内容是浮点值，
*  \details  则需要在此函数中将下发字符串重新转回浮点值。
*  \param screen_id 画面ID
*  \param control_id 控件ID
*  \param str 文本控件内容
*/
void NotifyText(uint16 screen_id, uint16 control_id, uint8 *str)
{
    if(screen_id==4)                                                                
    {                                                                            
        int32 value=0;                                                            
        sscanf(str,"%ld",&value);                                                    //把字符串转换为整数 
		}                                                                  
}                                                                                

/*!                                                                              
*  \brief  进度条控件通知                                                       
*  \details  调用GetControlValue时，执行此函数                                  
*  \param screen_id 画面ID                                                      
*  \param control_id 控件ID                                                     
*  \param value 值                                                              
*/                                                                              
void NotifyProgress(uint16 screen_id, uint16 control_id, uint32 value)           
{  
  //TODO: 添加用户代码
}                                                                                

/*!                                                                              
*  \brief  滑动条控件通知                                                       
*  \details  当滑动条改变(或调用GetControlValue)时，执行此函数                  
*  \param screen_id 画面ID                                                      
*  \param control_id 控件ID                                                     
*  \param value 值                                                              
*/                                                                              
void NotifySlider(uint16 screen_id, uint16 control_id, uint32 value)             
{                                                             
  //TODO: 添加用户代码
}

/*! 
*  \brief  仪表控件通知
*  \details  调用GetControlValue时，执行此函数
*  \param screen_id 画面ID
*  \param control_id 控件ID
*  \param value 值
*/
void NotifyMeter(uint16 screen_id, uint16 control_id, uint32 value)
{
    //TODO: 添加用户代码
}

/*! 
*  \brief  菜单控件通知
*  \details  当菜单项按下或松开时，执行此函数
*  \param screen_id 画面ID
*  \param control_id 控件ID
*  \param item 菜单项索引
*  \param state 按钮状态：0松开，1按下
*/
void NotifyMenu(uint16 screen_id, uint16 control_id, uint8 item, uint8 state)
{
    //TODO: 添加用户代码
}

/*! 
*  \brief  选择控件通知
*  \details  当选择控件变化时，执行此函数
*  \param screen_id 画面ID
*  \param control_id 控件ID
*  \param item 当前选项
*/
void NotifySelector(uint16 screen_id, uint16 control_id, uint8  item)
{
  //TODO: 添加用户代码
}

/*! 
*  \brief  定时器超时通知处理
*  \param screen_id 画面ID
*  \param control_id 控件ID
*/
void NotifyTimer(uint16 screen_id, uint16 control_id)
{
  //TODO: 添加用户代码
}

/*! 
*  \brief  读取用户FLASH状态返回
*  \param status 0失败，1成功
*  \param _data 返回数据
*  \param length 数据长度
*/
void NotifyReadFlash(uint8 status,uint8 *_data,uint16 length)
{
    //TODO: 添加用户代码
}

/*! 
*  \brief  写用户FLASH状态返回
*  \param status 0失败，1成功
*/
void NotifyWriteFlash(uint8 status)
{
    //TODO: 添加用户代码
}

/*! 
*  \brief  读取RTC时间，注意返回的是BCD码
*  \param year 年（BCD）
*  \param month 月（BCD）
*  \param week 星期（BCD）
*  \param day 日（BCD）
*  \param hour 时（BCD）
*  \param minute 分（BCD）
*  \param second 秒（BCD）
*/
void NotifyReadRTC(uint8 year,uint8 month,uint8 week,uint8 day,uint8 hour,uint8 minute,uint8 second)
{
  //TODO: 添加用户代码
}