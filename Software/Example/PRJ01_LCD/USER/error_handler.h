#ifndef ERROR_HANDLER_H
#define ERROR_HANDLER_H

#include <stdint.h>

// 定义错误枚举
typedef enum {
    ERROR_NONE = 0x00,      // 无错误
    ERROR_DHT11 = 0x01,     // DHT11传感器故障
    ERROR_MOTOR = 0x02,     // 电机故障
    ERROR_LIGHT_SENSOR = 0x04, // 光敏电阻故障
    ERROR_OTHER = 0x08      // 其他故障
} ErrorCode;

// 全局变量声明
extern uint8_t error_status;

// 函数声明
void ErrorHandler_Init(void);
void ErrorHandler_SetError(ErrorCode error);
void ErrorHandler_ClearError(ErrorCode error);
uint8_t ErrorHandler_CheckError(ErrorCode error);
void ErrorHandler_TriggerAlarm(void);
void ErrorHandler_DisableFunctions(void);

#endif // ERROR_HANDLER_H