#ifndef __BSP_THREADX_H
#define __BSP_THREADX_H
#include "main.h"


/* 队列与帧缓冲配置（严格 16 字节对齐，对应 TX_4_ULONG） */
#define FRAME_MAX_LEN   12
#define QUEUE_DEPTH     8   // 队列深度：最多缓存 8 帧连续指令（占用 8 * 16 = 128 字节 RAM）


typedef struct {
    uint8_t len;                    // 1 字节：有效数据长度
    uint8_t is_copy_cmd;            // 1 字节：是否为 copy 指令标志
    uint8_t reserved[2];            // 2 字节：对齐填充，凑齐 4 字节头部
    uint8_t data[FRAME_MAX_LEN];    // 12 字节：完整帧数据（总计 16 字节）
} UartRxFrame_t;

/* 声明外部队列句柄（实际定义在 bsp_threadx.c 中） */



extern TX_QUEUE g_usart1_rx_queue;

/* 声明初始化与解码接口 */



//void wifi_semaphore_xtask(void);

//void open_beep_sound(void);


#endif 

