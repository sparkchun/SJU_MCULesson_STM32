/**
  ******************************************************************************
  * 202412《单片机原理及应用》综合实践考试
  ******************************************************************************
**/
#include "bsp_adc.h"

static void ADCx_GPIO_Config(void)
{
	GPIO_InitTypeDef GPIO_InitStructure;
	
	// 打开 ADC IO端口时钟
	ADC_GPIO_APBxClock_FUN ( ADC_GPIO_CLK, ENABLE );
	
	// 配置 ADC IO 引脚模式
	// 必须为模拟输入
	GPIO_InitStructure.GPIO_Pin = ADC_PIN;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AIN;
	
	// 初始化 ADC IO
	GPIO_Init(ADC_PORT, &GPIO_InitStructure);				
}


static void ADCx_Mode_Config(void)
{
    ADC_InitTypeDef ADC_InitStructure;	
    // 打开ADC时钟
    ADC_APBxClock_FUN(ADC_CLK, ENABLE);
	
    // ADC 模式配置， 只使用一个ADC，属于独立模式
    ADC_InitStructure.ADC_Mode = ADC_Mode_Independent;
    // 如果单通道需要禁止扫描模式，多通道才要，
    ADC_InitStructure.ADC_ScanConvMode = DISABLE; 
    // 连续转换模式
    ADC_InitStructure.ADC_ContinuousConvMode = DISABLE; // 设置为查询模式时禁用连续转换
    // 不用外部触发转换，软件开启即可
    ADC_InitStructure.ADC_ExternalTrigConv = ADC_ExternalTrigConv_None;
    // 转换结果右对齐
    ADC_InitStructure.ADC_DataAlign = ADC_DataAlign_Right;
    // 转换通道1个
    ADC_InitStructure.ADC_NbrOfChannel = 1;	
    // 初始化ADC
    ADC_Init(ADCx, &ADC_InitStructure);
	
    // 配置ADC时钟为PCLK2的8分频，即9MHz
    RCC_ADCCLKConfig(RCC_PCLK2_Div8); 
    // 配置 ADC 通道转换顺序和采样时间
    ADC_RegularChannelConfig(ADCx, ADC_CHANNEL, 1, ADC_SampleTime_55Cycles5);
	
    // 注释掉中断配置部分
    // ADC_ITConfig(ADCx, ADC_IT_EOC, ENABLE);
	
    // 开启ADC
    ADC_Cmd(ADCx, ENABLE);
	
    // 初始化ADC 校准寄存器  
    ADC_ResetCalibration(ADCx);
    // 等待校准寄存器初始化完成
    while(ADC_GetResetCalibrationStatus(ADCx));
	
    // ADC开始校准
    ADC_StartCalibration(ADCx);
    // 等待校准完成
    while(ADC_GetCalibrationStatus(ADCx));
	
    // 由于没有采用外部触发，所以使用软件触发ADC转换 
    // 注释掉软件触发命令，因为我们将使用查询模式手动触发
    // ADC_SoftwareStartConvCmd(ADCx, ENABLE);
}

static void ADC_NVIC_Config(void)
{
  NVIC_InitTypeDef NVIC_InitStructure;
	// 优先级分组
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_1);

  // 配置中断优先级
  NVIC_InitStructure.NVIC_IRQChannel = ADC_IRQ;
  NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;
  NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1;
  NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
  NVIC_Init(&NVIC_InitStructure);
}

void ADCx_Init(void)
{
	ADCx_GPIO_Config();
	ADCx_Mode_Config();
	//ADC_NVIC_Config();
}

uint16_t Read_ADC_Value(void)
{
    // 启动 ADC 转换
    ADC_SoftwareStartConvCmd(ADCx, ENABLE);
    
    // 等待转换完成
    while (!ADC_GetFlagStatus(ADCx, ADC_FLAG_EOC));
    
    // 读取 ADC 转换结果
    return ADC_GetConversionValue(ADCx);
}