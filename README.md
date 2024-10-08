# SJU_MCULesson_STM32

## 介绍
STM32F103C8T6单片机课程配套学习资料

## 一、软硬件开发平台
### 1. 硬件平台
   - 核心板：LCKFB-DKX-STM32F103C8T6   [核心板及学习文档中心](https://wiki.lckfb.com/zh-hans/dkx-stm32f103c8t6/)  
   - 扩展板：EKB_SJU_STM32  
   - 下载器：DAP-LINK   
   - *逻辑分析仪：nanoDLA 
### 2. 软件平台  
   - IDE平台  
          1）Keil V5.32  
          2）STM32CubeMx　V6.12
   - 固件库版本： V3.5.0　　
   - 工具软件  
## 二、 学习板概况
### 1. 学习板整体硬件结构框架图
<img src=" https://gitee.com/sparkstudiosju/SJU_MCULesson_STM32/raw/master/Hardware/STM32%E5%AD%A6%E4%B9%A0%E6%9D%BF%E6%95%B4%E4%BD%93%E7%A1%AC%E4%BB%B6%E7%BB%93%E6%9E%84%E6%A1%86%E6%9E%B6.png" width="740" height="400" alt="stm32c8t6_EBK_HW_Framwork.png" align=center />  

### 2. 学习板硬件资源布局图  
<img src=" https://gitee.com/sparkstudiosju/SJU_MCULesson_STM32/raw/master/Hardware/STM32%E5%AD%A6%E4%B9%A0%E6%9D%BF%E7%A1%AC%E4%BB%B6%E5%B8%83%E5%B1%80%E5%9B%BE.png" width="700" height="600" alt="stm32c8t6_EBK_HW_Framwork.png" align=center /> 


### 3. 引脚分配图   
<img src=" https://foruda.gitee.com/images/1726110651489212334/8133ecc8_7406524.png" width="600" height="500" alt="stm32c8t6_EBK_HW_Layout.png" align=center />  


### 4. IO分配表  
[点击查看IO--外设分配图](https://gitee.com/sparkstudiosju/SJU_MCULesson_STM32/raw/master/Hardware/%E5%8D%95%E7%89%87%E6%9C%BAIO-%E5%A4%96%E8%AE%BE%E5%88%86%E9%85%8D%E8%A1%A8.png)

| **序号** | **IO类型** | **外设及端口名称**       | **IO口** | **复用**   | **备注**                                                                                                                          |
|--------|----------|-------------------|---------|----------|---------------------------------------------------------------------------------------------------------------------------------|
| 1      | Output   | LED4              | PC13    | N/A      | 阴极驱动（0-亮），与核心板用户调试指示灯同一端口，驱动电平-1                                                                                                |
| 2      | Output   | LED5              | PC14    | N/A      | 阴极驱动（0-亮）                                                                                                                       |
| 3      | Output   | LED6              | PC15    | N/A      | 阴极驱动（0-亮）                                                                                                                       |
| 4      | Output   | LED7              | PB7     | N/A      | 阴极驱动（0-亮）                                                                                                                       |
| 5      | Output   | 蜂鸣器Buzzer         | PA1     | N/A      | 高电平1-响                                                                                                                          |
| 6      | Output   | 线性马达LRA           | PB3     | JTAG     | 高电平1-震动。需要关闭默认JTAG复用功能                                                                                                          |
| 7      | Output   | 数码管驱动74HC595-DAT  | PB15    | N/A      | 数码管由74HC595驱动。DAT-串行数据输入端口。SHCP-内部移位脉冲,Shift_CLK,STCP-锁存并行输出脉冲,Storage_CLK。<br>注：各个学习板数码管共阴或共阳并不完全一直，需要查看学习板背面共阴/共阳的跳线          |
| 8      | Output   | 数码管驱动74HC595-SHCP | PB13    | N/A      |                                                                                                                                 |
| 9      | Output   | 数码管驱动74HC595-STCP | PB14    | N/A      |                                                                                                                                 |
| 10     | Output   | W2812B RGB彩灯      | PA7     | spi1     | 含W2812B芯片RGB彩灯，单向单线协议控制，设置外部扩展接口。SPI1_DAT复用端口，可用SPI+DMA方式模式实现高级控制。<br>参考: https://blog.csdn.net/qq_44810226/article/details/120154984 |
| 11     | Output   | PWM-舵机接口          | PB0     | TIM3_CH3 | PWM输出，控制方式1）普通PO控制；2）定时器PWM输出控制                                                                                                 |
| 12     | Input    | KEY1              | PB1     | N/A      | 外部上拉，常规高电平                                                                                                                      |
| 13     | Input    | KEY2              | PA4     | N/A      | 需设置为内部上拉输入                                                                                                                      |
| 14     | Input    | EC11编码开关-A相       | PB4     | TIM3-CH1 | 编码开关正交端口，AB相上拉至5V，EC11转一圈每相输出20个脉冲。<br>识别实现方式：<br>1）GPIO状态法读取识别旋转方向。<br>2）TIM3-CH1/CH2，采用定时器3高级功能实现                                     |
| 15     | Input    | EC11编码开关-B相       | PB5     | TIM3-CH2 |                                                                                                                                 |
| 16     | Input    | EC11编码开关-SW       | PB12    | N/A      | 需配置为内部上拉输入                                                                                                                      |
| 17     | I/O      | 温湿度传感器-DHT11      | PA11    | N/A      | DHT11H和DS18B20共用一个端口（同时工作互不干扰），1-Wire通讯协议                                                                                       |
| 18     | I/O      | 温度传感器-DS18B20     | PA11    | N/A      |                                                                                                                                 |
| 19     | Output   | CH340-RX          | PA9     | TX1      | UART1的CH340芯片USB转串口扩展                                                                                                           |
| 20     | Input    | CH340-TX          | PA10    | RX1      | H11排针需跳帽短接                                                                                                                      |
| 21     | AnalogIn | 电位器               | PA0     | N/A      | 配置为模拟输入端                                                                                                                        |
| 22     | Output   | AT24C02-SCL       | PB10    | N/A      | i2c总线时钟                                                                                                                         |
| 23     | I/O      | AT24C02-DAT       | PB11    | N/A      | i2c总线数据                                                                                                                         |
| 24     | Output   | OLED显示屏-SCL       | PB9     | N/A      | OLED- 时钟线，4线OLED支持I2C协议，预留扩展端口支持连接SPI接口和带字库OLED                                                                                 |
| 25     | I/O      | OLED显示屏-SDA       | PB8     | N/A      | OLED-- 数据线                                                                                                                      |
| 26     | Output   | OLED显示屏-RES       | X       |          | 7PIN-OLED预留接口，需要用杜邦线连接至单片机GPIO                                                                                                  |
| 27     |          | OLED显示屏-DC        | X       |          | 7PIN-OLED预留接口，需要用杜邦线连接至单片机GPIO                                                                                                  |
| 28     |          | OLED显示屏-CS        | X       |          | 7PIN-OLED预留接口，需要用杜邦线连接至单片机GPIO                                                                                                  |
| 29     | Output   | DAC- MCP4725-SCL  | X       |          | 芯片预留接口，需要用杜邦线连接至单片机GPIO                                                                                                         |
| 30     | I/O      | DAC- MCP4725-DAT  | X       |          | 芯片预留接口，需要用杜邦线连接至单片机GPIO                                                                                                         |




#### 参与贡献

1.  Fork 本仓库
2.  新建 Feat_xxx 分支
3.  提交代码
4.  新建 Pull Request


#### 特技

1.  使用 Readme\_XXX.md 来支持不同的语言，例如 Readme\_en.md, Readme\_zh.md
2.  Gitee 官方博客 [blog.gitee.com](https://blog.gitee.com)
3.  你可以 [https://gitee.com/explore](https://gitee.com/explore) 这个地址来了解 Gitee 上的优秀开源项目
4.  [GVP](https://gitee.com/gvp) 全称是 Gitee 最有价值开源项目，是综合评定出的优秀开源项目
5.  Gitee 官方提供的使用手册 [https://gitee.com/help](https://gitee.com/help)
6.  Gitee 封面人物是一档用来展示 Gitee 会员风采的栏目 [https://gitee.com/gitee-stars/](https://gitee.com/gitee-stars/)
