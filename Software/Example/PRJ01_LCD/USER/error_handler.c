#include "error_handler.h"
#include <stdio.h>

// 全局变量定义
uint8_t error_status = ERROR_NONE;

// 初始化错误管理模块
void ErrorHandler_Init(void) {
    error_status = ERROR_NONE;  // 初始化错误状态
    // 初始化报警外设（如蜂鸣器、LED）
    printf("ErrorHandler initialized!\n");
}

// 设置错误状态
void ErrorHandler_SetError(ErrorCode error) {
    error_status |= error;  // 设置对应错误位
}

// 清除错误状态
void ErrorHandler_ClearError(ErrorCode error) {
    error_status &= ~error;  // 清除对应错误位
}

// 检查是否有特定错误
uint8_t ErrorHandler_CheckError(ErrorCode error) {
    return (error_status & error) ? 1 : 0;
}

// 触发报警
void ErrorHandler_TriggerAlarm(void) {
    if (error_status != ERROR_NONE) {
        // 打开蜂鸣器和红灯
        printf("Alarm ON!\n");
    } else {
        // 关闭蜂鸣器和红灯
        printf("Alarm OFF!\n");
    }
}

// 停用相关功能
void ErrorHandler_DisableFunctions(void) {
    if (error_status & ERROR_DHT11) {
        // 停用依赖DHT11的功能
        printf("DHT11 functions disabled!\n");
    }
    if (error_status & ERROR_MOTOR) {
        // 停用依赖电机的功能
        printf("Motor functions disabled!\n");
    }
    if (error_status & ERROR_LIGHT_SENSOR) {
        // 停用依赖光敏电阻的功能
        printf("Light sensor functions disabled!\n");
    }
}