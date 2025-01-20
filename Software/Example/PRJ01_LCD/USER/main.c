
  ******************************************************************************
  * @file    main.c
  * @author  SparkStudio
  * @version V1.0
  * @date    2024-09-xx
  * @brief    
  ******************************************************************************
  * @attention
  *
  * ʵ��ƽ̨:SJU_EKB STM32 ѧϰ�� 
  * ��̳    :
  * �Ա�    : 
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

// �������ö��,����Ӳ��ʵ�����ɾ��
typedef enum {
    ERROR_NONE = 0x00,      // �޴���
    ERROR_DHT11 = 0x01,     // DHT11����������
    ERROR_MOTOR = 0x02,     // �������
    ERROR_LIGHT_SENSOR = 0x04, // �����������
    ERROR_OTHER = 0x08      // ��������
} ErrorCode;

// ����ϵͳ״̬
typedef enum {
    SYSTEM_NORMAL,  // ϵͳ����
    SYSTEM_ALARM    // ϵͳ����
} SystemState;


uint8_t HardError_Flag=0;

uint16_t systick_flag=0;

uint8_t Tim_1s_event_Flag=0; //1�붨ʱ�¼���־λ�����ڲ���

/*************************/
/**  ����ͨ����ر���  **/
uint8  cmd_buffer[CMD_MAX_SIZE];     // ָ���

/**
  * @brief  ����ʱ����
  * @param  nCount ��ʱֵ  
  * @retval None
**/
void Delay(__IO uint32_t nCount)	 //�򵥵���ʱ����
{
	for(; nCount != 0; nCount--);
}


/**
  * @brief  ΢����ʱ����
  * @param  delay_num ��ʱֵ ��72Mϵͳʱ���£�������ʱʱ��Լ =420ns+ (delay_num-1) * 130ns ��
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
  * @brief  LED��˸����LED4��LED6ͬʱ��˸��LED5��LED7ͬʱ��˸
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
  * @brief  ����������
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
  * @brief  while(1)ѭ������
  * @param  None
  * @retval int
**/
void Loop_Task(void)
{
		LED_Flash();//LED��˸
		Buzzer_beep();//����������
}
/**
* @brief  ����1������ʱ:����������
  * @param  None
  * @retval None
**/
void Key1_Task()
{
	Buzzer_beep();
}
/**
* @brief  ����2������ʱ:LED��˸
  * @param  None
  * @retval None
**/
void Key2_Task()
{
	LED_Flash();
}

/**
* @brief  ����1��2ͬʱ������ʱ:LED��˸
* @param  None
* @retval None
**/
void KeyB_Task()
{
		LED_Flash(); // LED��˸
		Buzzer_beep(); // ����������
}

/**
  * @brief  LRA���ƺ���
  * @param  None
  * @retval None
**/
void LRA_FOR_KEY(void)
{
	LRA_ON; Delay(0x8ffff);
	LRA_OFF;
}

/**
  * @brief  ѭ������������
  * @param  None
  * @retval None
**/
void Loop_Task_KEY(void)
{
	switch(KeyScan())
	{
		case 0x01: LRA_FOR_KEY(); Key1_Task();
			break;
		case 0x02: LRA_FOR_KEY(); Key2_Task();
			break;
		case 0x03: LRA_FOR_KEY(); KeyB_Task();
			break;
		default:
			break;
	}
}

/**
  * @brief  LRA���Ժ���
  * @param  None
  * @retval None
**/
void LRA_Test(void)
{
	LRA_ON; Delay(0x8ffff); 
	LRA_OFF; Delay(0xfffff); 
}

/**
  * @brief  �߶�����ܲ�����ʾ0-9
  * @param  None
  * @retval None
**/
void Seg7_Test(void)
{
	uint8_t i;
	for(i = 0; i < 10; i++)
	{
		SendTo_595(i);
		Delay(0xfffff);
	}	 
}

/**
  * @brief  systick ms��ʱ����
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
    qsize size = 0;   
    size = queue_find_cmd(cmd_buffer, CMD_MAX_SIZE);  // ���մ������ݲ�ȡһ��ָ��         

    if(size > 0 && cmd_buffer[1] != 0x07)  // ���յ�ָ���Ҳ��Ǵ�������ָ��
    {                                                                           
        ProcessMessage((PCTRL_MSG)cmd_buffer, size);  // ָ���  
    } 
}

/**
 * @brief �¶ȴ��������Ժ���
 * @details ��ȡDHT11��DS18B20���¶����ݲ�ͨ��UART�ϴ�
 */
void Test_1_Wire(void)
{		
		DHT11_Data dht11_data ;
		float TH_ds18b20;	
    dht11_data = DHT11_Read(); // ��ȡDHT11��ʪ������
    printf("DTH11: H=%.1f%% T=%.1f , DATA=%d %d %d %d sum=%d check=%d\r\n", dht11_data.humidity, dht11_data.temperature,dht11_data.recdata[0], dht11_data.recdata[1], dht11_data.recdata[2], dht11_data.recdata[3],	 dht11_data.sum, dht11_data.check);
}

/**
 * @brief �¶ȴ��������Ժ���
 * @details ��ȡDHT11��DS18B20���¶����ݲ�ͨ��UART�ϴ�
 */
void Test_1_Wire(void)
{		
		DHT11_Data dht11_data ;
		float TH_ds18b20;	
    dht11_data = DHT11_Read(); // ��ȡDHT11��ʪ������
    printf("DTH11: H=%.1f%% T=%.1f , DATA=%d %d %d %d sum=%d check=%d\r\n", dht11_data.humidity, dht11_data.temperature,dht11_data.recdata[0], dht11_data.recdata[1], dht11_data.recdata[2], dht11_data.recdata[3],	 dht11_data.sum, dht11_data.check);
}

/**
  * @brief  Ӳ����ʼ������
  * @param  None
  * @retval int
**/
void HW_Init(void)
{
  		DebugUsart_Config();                // ���õ��Դ���
      printf("Init LED_GPIO......\r\n");
   		LED_GPIO_Config();                  // LED�Ƴ�ʼ��
      printf("Init LED_GPIO_CONFIG Done.\r\n");
      printf("BUZZER_GPIO......\r\n");
  		BUZZER_GPIO_Config();               // ��������ʼ��
      printf("BUZZER_GPIO_CONFIG Done.\r\n");
      printf("Init KEY_GPIO......\r\n");
  		KEY_GPIO_Config();                  // ������ʼ��
      printf("KEY_GPIO Init Done.\r\n");
      // printf("Initializing Key Interrupt GPIO...\n");
      // KEY_INT_GPIO_Config();             // ��ʼ�������ж�GPIO
      // printf("Initializing LRA GPIO...\n");
      // LRA_GPIO_Config();                  // ��ʼ��LRA I/O
      // printf("Initializing 7-Segment Display GPIO...\n");
      printf("Init Timer2 ......\r\n");
      Tim_Config_NVIC_Init();             // ��ʼ����ʱ��
      printf("Timer2 Initialized.\r\n");
      printf("Init ADC ......\r\n");
      ADCx_Init();                        // ��ʼ��ADC
      printf("ADC Initialized.\r\n");
      printf("Init DHT11 GPIO ......\r\n");
      DHT11_GPIO_Config();                // ��ʼ��DHT11������GPIO
      printf("DHT11 GPIO Initialized.\r\n");
}

/**
  * @brief  main����
  * @param  None
  * @retval int
**/
int main(void)
{
	uint16_t ADCode; // ģ��ת������ADCֵ
	char buffer[100];
	HW_Init(); // Ӳ����ʼ��
	
	//��մ��ڽ��ջ�����                                                          
  queue_reset();  
	
	Seg7_Test();//�������ʾ	
	USART_SendString(Debug_USARTx,"this is my first hello !\n");
	printf(" \n");
	while(1)
	{   
		HMI_Process();  // ����HMI����                                                                    
		ADCode = Read_ADC_Value(); // ��ȡADCת��ֵ
		// ����ʵ�ʵ�ѹ
		float voltage = ADCode * VOLTAGE_SCALE_FACTOR; // �����ѹ	

		// ʹ��sprintf��ʽ���ַ���д��buffer
		sprintf((char*)buffer, "ADCode: %u, V= %.3f V\n", ADCode, voltage);
		SetTextValue(0, 11, buffer);		// 11�ſؼ���ʾADCֵ
		SetTextInt32(0, 1, ADCode, 0, 0); // 1�ſؼ���ʾADCֵ
		SetTextFloat(0, 4, voltage, 3, 1); // 4�ſؼ���ʾ��ѹֵ
		SetMeterValue(0, 13, voltage * 1000);  
		SysTick_Delay_ms(200);
	}
}

/*! 
*  \brief  ��Ϣ��������
*  \param msg ��������Ϣ
*  \param size ��Ϣ����
*/
void ProcessMessage(PCTRL_MSG msg, uint16 size)
{
    uint8 cmd_type = msg->cmd_type;                    // ָ������
    uint8 ctrl_msg = msg->ctrl_msg;                    // ��Ϣ����
    uint8 control_type = msg->control_type;            // �ؼ�����
    uint16 screen_id = PTR2U16(&msg->screen_id);      // ����ID
    uint16 control_id = PTR2U16(&msg->control_id);     // �ؼ�ID
    uint32 value = PTR2U32(msg->param);                // ����ֵ

    switch(cmd_type)
    {  
    case NOTIFY_TOUCH_PRESS:                          // ����������
    case NOTIFY_TOUCH_RELEASE:                        // �������ɿ�
        NotifyTouchXY(cmd_buffer[1], PTR2U16(cmd_buffer + 2), PTR2U16(cmd_buffer + 4)); 
        break;                                                                    
    case NOTIFY_WRITE_FLASH_OK:                       // дFLASH�ɹ�
        NotifyWriteFlash(1);                                                      
        break;                                                                    
    case NOTIFY_WRITE_FLASH_FAILD:                    // дFLASHʧ��
        NotifyWriteFlash(0);                                                      
        break;                                                                    
    case NOTIFY_READ_FLASH_OK:                        // ��ȡFLASH�ɹ�
        NotifyReadFlash(1, cmd_buffer + 2, size - 6);       // ȥ��֡ͷ֡β
        break;                                                                    
    case NOTIFY_READ_FLASH_FAILD:                     // ��ȡFLASHʧ��
        NotifyReadFlash(0, 0, 0);                                                   
        break;                                                                    
    case NOTIFY_READ_RTC:                             // ��ȡRTCʱ��
        NotifyReadRTC(cmd_buffer[2], cmd_buffer[3], cmd_buffer[4], cmd_buffer[5],
                     cmd_buffer[6], cmd_buffer[7], cmd_buffer[8]);
        break;
    case NOTIFY_CONTROL:
        {
            if(ctrl_msg == MSG_GET_CURRENT_SCREEN)      // ����ID�仯֪ͨ
            {
                NotifyScreen(screen_id);               // �����л�֪ͨ����
            }
            else
            {
                switch(control_type)
                {
                case kCtrlButton:                     // ��ť�ؼ�
                    NotifyButton(screen_id, control_id, msg->param[1]);                  
                    break;                                                             
                case kCtrlText:                       // �ı��ؼ�
                    NotifyText(screen_id, control_id, msg->param);                       
                    break;                                                             
                case kCtrlProgress:                   // �������ؼ�
                    NotifyProgress(screen_id, control_id, value);                        
                    break;                                                             
                case kCtrlSlider:                     // �������ؼ�
                    NotifySlider(screen_id, control_id, value);                          
                    break;                                                             
                case kCtrlMeter:                      // �Ǳ��ؼ�
                    NotifyMeter(screen_id, control_id, value);                           
                    break;                                                             
                case kCtrlMenu:                       // �˵��ؼ�
                    NotifyMenu(screen_id, control_id, msg->param[0], msg->param[1]);      
                    break;                                                              
                case kCtrlSelector:                   // ѡ��ؼ�
                    NotifySelector(screen_id, control_id, msg->param[0]);                
                    break;                                                              
                case kCtrlRTC:                        // ʱ��ؼ�
                    NotifyTimer(screen_id, control_id);
                    break;
                default:
                    break;
                }
            } 
            break;  
        } 
    case NOTIFY_HandShake:                            // ����֪ͨ                                                     
        NOTIFYHandShake();
        break;
    default:
        break;
    }
}

/*! 
*  \brief  ����֪ͨ
*/
void NOTIFYHandShake()
{
   SetButtonValue(3, 2, 1);
}

/*! 
*  \brief  �л���Ļ֪ͨ
*  \details  �л�ǰ��Ļ�Ĳ���(�л���Ļ)ʱִ�д˺���
*  \param screen_id �л�ǰ��ĻID
*/
void NotifyScreen(uint16 screen_id)
{
    //TODO: �����л���Ļ���߼�
}

/*! 
*  \brief  ����֪ͨ
*  \param press 1��ʾ���£�0��ʾ�ɿ�
*  \param x x����
*  \param y y����
*/
void NotifyTouchXY(uint8 press, uint16 x, uint16 y)
{ 
    //TODO: ���������¼�
}

/*! 
*  \brief  ����UI
*  ע�ͣ�����UIʱ��Ҫ���ݵ�ǰ״̬ˢ�½���
*/ 
void UpdateUI()
{
  //TODO: ����UI�߼�
}

/*! 
*  \brief  ��ť״̬֪ͨ
*  \details  ��ť״̬�仯ʱִ�д˺���
*  \param screen_id ��ĻID
*  \param control_id �ؼ�ID
*  \param state ��ť״̬ 0��ʾ�ɿ���1��ʾ����
*/
void NotifyButton(uint16 screen_id, uint16 control_id, uint8 state)
{ 
  static unsigned char btn_cnt = 0;
  //TODO: ������ť״̬�仯  
	if(screen_id == 0)
  {
      if(control_id == 3 && state == 1)
      {
        SetTextInt32(0, 7, ++btn_cnt, 0, 0);
      }
      if(control_id == 9 && state == 1)
      {
        SetTextInt32(0, 7, --btn_cnt, 0, 0);
      }
  }	
}

/*! 
*  \brief  ѡ��ؼ�֪ͨ
*  \details  ѡ��ؼ�״̬�仯ʱִ�д˺���
*  \param screen_id ��ĻID
*  \param control_id �ؼ�ID
*  \param str ѡ��ؼ����ַ���
*/
void NotifyText(uint16 screen_id, uint16 control_id, uint8 *str)
{
    if(screen_id == 4)                                                                
    {                                                                            
        int32 value = 0;                                                            
        sscanf(str, "%ld", &value);   
		// ����ѡ��ؼ���ֵ 
	}                                                                  
}                                                                                

/*!                                                                              
*  \brief  �������ؼ�֪ͨ                                                       
*  \details  �������ؼ�״̬�仯ʱִ�д˺���                                  
*  \param screen_id ��ĻID                                                      
*  \param control_id �ؼ�ID                                                     
*  \param value ֵ                                                              
*/                                                                              
void NotifyProgress(uint16 screen_id, uint16 control_id, uint32 value)           
{  
  //TODO: �����������ؼ����߼�
}                                                                                

/*!                                                                              
*  \brief  �������ؼ�֪ͨ                                                       
*  \details  �������ؼ�״̬�仯ʱִ�д˺���                  
*  \param screen_id ��ĻID                                                      
*  \param control_id �ؼ�ID                                                     
*  \param value ֵ                                                              
*/                                                                              
void NotifySlider(uint16 screen_id, uint16 control_id, uint32 value)             
{                                                             
  //TODO: �����������ؼ����߼�
}

/*! 
*  \brief  �Ǳ��ؼ�֪ͨ
*  \details  �Ǳ��ؼ�״̬�仯ʱִ�д˺���
*  \param screen_id ��ĻID
*  \param control_id �ؼ�ID
*  \param value ֵ
*/
void NotifyMeter(uint16 screen_id, uint16 control_id, uint32 value)
{
    //TODO: �����Ǳ��ؼ����߼�
}

/*! 
*  \brief  �˵��ؼ�֪ͨ
*  \details  �˵��ؼ�״̬�仯ʱִ�д˺���
*  \param screen_id ��ĻID
*  \param control_id �ؼ�ID
*  \param item �˵���
*  \param state ��ť״̬ 0��ʾ�ɿ���1��ʾ����
*/
void NotifyMenu(uint16 screen_id, uint16 control_id, uint8 item, uint8 state)
{
    //TODO: �����˵��ؼ����߼�
}

/*! 
*  \brief  ѡ��ؼ�֪ͨ
*  \details  ѡ��ؼ�״̬�仯ʱִ�д˺���
*  \param screen_id ��ĻID
*  \param control_id �ؼ�ID
*  \param item ��ǰѡ�����
*/
void NotifySelector(uint16 screen_id, uint16 control_id, uint8 item)
{
  //TODO: ����ѡ��ؼ����߼�
}

/*! 
*  \brief  ��ʱ��֪ͨ
*  \param screen_id ��ĻID
*  \param control_id �ؼ�ID
*/
void NotifyTimer(uint16 screen_id, uint16 control_id)
{
  //TODO: ������ʱ�����߼�
}

/*! 
*  \brief  ��ȡFLASH״̬֪ͨ
*  \param status 0��ʾʧ�ܣ�1��ʾ�ɹ�
*  \param _data ��ȡ������
*  \param length ���ݳ���
*/
void NotifyReadFlash(uint8 status, uint8 *_data, uint16 length)
{
    //TODO: ������ȡFLASH���߼�
}

/*! 
*  \brief  дFLASH״̬֪ͨ
*  \param status 0��ʾʧ�ܣ�1��ʾ�ɹ�
*/
void NotifyWriteFlash(uint8 status)
{
    //TODO: ����дFLASH���߼�
}

/*! 
*  \brief  ��ȡRTCʱ��
*  \param year �꣨BCD�룩
*  \param month �£�BCD�룩
*  \param week ���ڣ�BCD�룩
*  \param day �գ�BCD�룩
*  \param hour ʱ��BCD�룩
*  \param minute �֣�BCD�룩
*  \param second �루BCD�룩
*/
void NotifyReadRTC(uint8 year, uint8 month, uint8 week, uint8 day, uint8 hour, uint8 minute, uint8 second)
{
  //TODO: ������ȡRTC���߼�
}