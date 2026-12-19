/*
  ******************************************************************************
  * Copyright (c) 2024 Yspring.
  * All rights reserved..
  * @file    uart.H
  * @version V1.0.0
  * @date    2024
  * @author  Yspring Firmware Team  
  * @brief   uart Header Code.
  ******************************************************************************      
*/
#ifndef __UART_H
#define __UART_H


#ifdef __cplusplus
extern "C" {
#endif
    
#include "main.h"		
#include <stdint.h>  


void UART1_Int_Call(void);


void UART2_Configuration(void);//void UART1_Configuration(void);





<<<<<<< HEAD
=======


>>>>>>> 9accb97395001de9c0844bb1d05a7c9ad6c06ca4

void My_UART_SendChar(uint8_t ch) ;


#ifdef __cplusplus
}
#endif

#endif /* __UART_H */

