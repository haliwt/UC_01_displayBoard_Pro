#ifndef __BSP_KEY_H
#define __BSP_KEY_H
#include "main.h"
#include "gpio.h"


#define KEY_POWER_VALUE()         ((GPIOA->IDR & LL_KEY_POWER_Pin) ? 1 : 0 )//sys_read_gpio_pin_value(GPIOD, KEY_POWER_Pin) //GPIO_1 按键按下，返回�??: 1

#define KEY_AI_VALUE()          ((GPIOB->IDR & LL_KEY_AI_Pin) ? 1 : 0 )


#define KEY_FAN_VALUE()           ((GPIOA->IDR & LL_KEY_FAN_Pin) ? 1 : 0 )

#define KEY_PLASMA_VALUE()            ((GPIOA->IDR & LL_KEY_PLASMA_Pin) ? 1 : 0 )

//WATER KEY 
#define KEY_WATER_VALUE()      ((GPIOB->IDR & LL_KEY_WATER_Pin) ? 1 : 0 )




typedef struct {
    bool     wait_ack_flag;   // 是否正在等待主板应答 (true: 等待中, false: 已收到或无需等待)
    uint8_t  retry_count;     // 当前已发送次数 (最多发 2 次)
    uint8_t  cmd;             // 待重发的命令字 (如 0x01)
    uint8_t  param;           // 待重发的参数 (如 0x01 或 0x00)
    ULONG    last_send_tick;  // 上次发送时的系统 Tick (假设 1 tick = 1ms)
} cmd_retry_t;

extern cmd_retry_t g_cmd_retry ;



typedef enum{

    KEY_DOWN,
	KEY_UP
}key_state;

extern uint8_t key_worked_f;
//extern uint8_t key_long_f;
extern uint16_t key_data;
extern uint16_t key_time;




void key_power_short_handler(void);

void key_power_long_handler(void);

void key_ai_short_handler(void);

void key_fan_short_handler(void);

void key_water_short_handler(void);



void key_plasma_short_handler(void);

void ai_module_hanlder(void);



#endif 

