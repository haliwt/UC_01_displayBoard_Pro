/*
  ******************************************************************************
  * Copyright (c) 2024 Yspring.
  * All rights reserved..
  * @file    uart.C
  * @author  Yspring Firmware Team  
  * @brief   uart Source Code.
  ******************************************************************************      
*/

#include "uart.h"   
#include "ys32t031.h"
#include "bsp.h"

void UART1_Int_Call(void)
{

  volatile uint8_t data ;
  if(LL_UART_IsActiveFlag_RXNE(UART1)&& LL_UART_IsEnabledIT_RXNE(UART1))
  {
    /* USER CODE BEGIN Code_UART1_Int_Call_UART_FLAG_RXNE */
     // UART_ReceiveData(UART1);
     data = LL_UART_ReceiveData8(UART1);
	 usart1_isr_callback_handler(data);
    
    /* USER CODE END Code_UART1_Int_Call_UART_FLAG_RXNE */
  }

  if (LL_UART_IsActiveFlag_TC(UART1) && LL_UART_IsEnabledIT_TC(UART1))
  {
    /* USER CODE BEGIN Code_UART1_Int_Call_UART_FLAG_TC */
    
    /* USER CODE END Code_UART1_Int_Call_UART_FLAG_TC */
    LL_UART_ClearFlag_TC(UART1);
  }

  UART1->ICR = 0xFF;
}






/**
  * @brief  UART1 DMA 发送函数（非阻塞）
  * @param  pData: 待发送的数据缓冲区指针
  * @param  Size:  发送数据长度
  */
void UART1_DMA_Disp_Send(const uint8_t *pData, uint16_t Size)
{

  /* 1. 安全边界检查：指针为空或长度为0时直接退出，拒绝非法非法操作 */
  if (pData == NULL || Size == 0) return ;
  /* 1. 等待上一次 DMA 发送完成（如果通道还开启着，说明还没发完） */
  while(LL_DMA_IsEnabledChannel(DMA, LL_DMA_CHANNEL_1));

  /* 2. 清除通道 1 的传输完成标志位 */
  LL_DMA_ClearFlag_TC1(DMA);

  /* 3. 动态重新配置内存地址和数据长度 */
  LL_DMA_SetMemoryAddress(DMA, LL_DMA_CHANNEL_1, (uint32_t)pData);
  LL_DMA_SetDataLength(DMA, LL_DMA_CHANNEL_1, Size);

  /* 4. 使能 DMA 通道，立刻启动硬件级发送 */
  LL_DMA_EnableChannel(DMA, LL_DMA_CHANNEL_1);
}


#if 0
/**
  * @brief  UART2 DMA 发送函数（非阻塞）
  */
void UART2_DMA_Wifi_Send(const uint8_t *pData, uint16_t Size)
{

  /* 1. 安全边界检查：指针为空或长度为0时直接退出，拒绝非法非法操作 */
  if (pData == NULL || Size == 0) return ;
  
  while(LL_DMA_IsEnabledChannel(DMA, LL_DMA_CHANNEL_2));
  LL_DMA_ClearFlag_TC2(DMA);

  LL_DMA_SetMemoryAddress(DMA, LL_DMA_CHANNEL_2, (uint32_t)pData);
  LL_DMA_SetDataLength(DMA, LL_DMA_CHANNEL_2, Size);

  LL_DMA_EnableChannel(DMA, LL_DMA_CHANNEL_2);
}


#endif 


/* USER CODE BEGIN fputc */
//#if defined ( __CC_ARM )
int fputc(int ch, FILE *f)
{
  uint32_t timeout = 50000; // 根据波特率设定合理的超时计数
  LL_UART_TransmitData8(UART1, ch);
// while(LL_UART_IsActiveFlag_TC(UART1) == RESET){//增加超时跳出，防止串口硬件异常时卡死全系统
   
//        if (--timeout == 0) {
//            return ch; // 超时了，直接退出，不陪它死等
//        }
//    }
  while (!LL_UART_IsActiveFlag_TXE(UART1));

  return ch;
}
////#elif defined ( __GNUC__ )
//int _write(int file, char *ptr, int len)
//{
//  for (int i = 0; i < len; ++i)
//  {
//    LL_UART_TransmitData8(UART1, ptr[i]);
//    while(LL_UART_IsActiveFlag_TC(UART1) == RESET);
//  }
//  return len;
//}
//#endif
/* USER CODE END fputc */


// 自己写一个安全的、绝对不依赖 C 库的字符发送函数
void My_UART_SendChar(uint8_t ch) 
{
    // 只有时钟开启且寄存器有效时，这样写才安全
    // 如果怕卡死，这里甚至不需要等
    UART1->TDR = ch; 
}



