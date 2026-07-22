#ifndef __BSP_TIME_H
#define __BSP_TIME_H
#include "main.h"


// 定时器结构体
typedef struct {

    bool     g_key_set_timer_flag; 
	//bool     g_one_hour_left;
    volatile     bool     g_timer_flag; 
    int8_t   g_time_hours;    // 当前剩余小时 (0~99)
    int8_t   g_time_minutes;  // 当前剩余分钟 (0~59)
    int8_t   g_time_seconds;  // 当前剩余秒数 (0~59)
    bool     g_has_been_key_flag;
	bool     is_minute_mode; // false: 显示小时模式， true: 显示分钟模式
	bool     is_first_one_hour;
 
    bool     is_running;      // 运行状态
    bool     is_timeout;      // 定时到达标志
} Timer_TypeDef;

// 实例化全局变量
extern Timer_TypeDef time_t;






#endif 

