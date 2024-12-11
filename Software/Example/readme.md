# 例程文件夹 
### 一、基础案例递增组  
在案例0基础上逐个增加外设功能的基础案例   
1. EX0_LED      案例0-4个LED控制 
2. EX1_Buzzer 案例1-增加蜂鸣器控制 
3. EX2_KEY    案例2-增加按键识别功能--delay演示状态机扫描法
4. EX3_LRA    案例3-增加线性马达震动反馈功能
5. EX4_1_Seg7_Regularize  案例4.1 对案例4进行函数封装规整 
6. EX4_Seg7    案例4-增加数码管显示功能
7. EX5_KEY_EXTI   案例5- 增加按键中断功能，实现蜂鸣器简单控制
8. EX6_SYSTICK-副本  案例6- 增加systick实现延时和定时中断  
SYSTICK 详细讲解文章链接 https://blog.csdn.net/zhunyan/article/details/143221247
9. EX7_Tim     案例7-增加通用定时器TIM2的使用案例，实现1秒周期内蜂鸣器响亮控制
10. EX8_UARTBasic	案例8-增加串口USART1的基本发送功能，并将printf重定向到USART1,可以发送字符串
11. EX8_UARTpro	  案例8pro-增加串口接收和回显功能。
12. EX9_ADC       案例9--增加ADC功能，ADC1-IN0采集电位器电压转为数字量并通过公式转为模拟电压，通过usart1输出。同时4个LED用于演示指示电量

### 二、综合应用案例组
1.  EX_Template   综合案例， 包含外设测试复杂控制功能实现
2. EX_Template - 副本  