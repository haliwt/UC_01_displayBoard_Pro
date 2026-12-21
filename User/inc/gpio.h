#ifndef __GPIO_H
#define __GPIO_H
#include "main.h"

/* Private defines -----------------------------------------------------------*/


//KEY INPUT GPIO 

#define KEY_POWER_GPIO_Port 			GPIOA
#define LL_KEY_POWER_Pin 				LL_GPIO_PIN_1

#define KEY_FAN_GPIO_Port 				GPIOA
#define LL_KEY_FAN_Pin 					LL_GPIO_PIN_2

#define KEY_AI_GPIO_Port 				GPIOB
#define LL_KEY_AI_Pin 					LL_GPIO_PIN_3

#define KEY_WATER_GPIO_Port 			GPIOB
#define LL_KEY_WATER_Pin 				LL_GPIO_PIN_4

#define KEY_PLASMA_GPIO_Port 			GPIOA
#define LL_KEY_PLASMA_Pin 				LL_GPIO_PIN_15



/**************************************/
//LED GPIO

#define LED_PWR_GPIO_Port 					GPIOA
#define LL_LED_PWR_Pin 						LL_GPIO_PIN_0

#define LED_HUM_GPIO_Port GPIOA
#define LL_LED_HUM_Pin LL_GPIO_PIN_3

#define LED_PLASMA_GPIO_Port GPIOB
#define LL_LED_PLASMA_Pin LL_GPIO_PIN_5

#define LED_AI_GPIO_Port GPIOB
#define LL_LED_AI_Pin LL_GPIO_PIN_6

#define LED_WATER_GPIO_Port GPIOB
#define LL_LED_WATER_Pin LL_GPIO_PIN_7

#define LED_FAN_GPIO_Port GPIOF
#define LL_LED_FAN_Pin LL_GPIO_PIN_3

#define LED_POWER_GPIO_Port GPIOF
#define LL_LED_POWER_Pin LL_GPIO_PIN_4


//TM1639 GPIO
#define MCU_STB_GPIO_Port GPIOB
#define LL_MCU_STB_Pin LL_GPIO_PIN_12

#define MCU_CLK_GPIO_Port GPIOB
#define LL_MCU_CLK_Pin LL_GPIO_PIN_13

#define MCU_DIO_GPIO_Port GPIOB
#define LL_MCU_DIO_Pin LL_GPIO_PIN_14







void GPIO_Configuration(void);



#endif 

