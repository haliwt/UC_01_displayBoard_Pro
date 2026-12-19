#ifndef __BSP_USART_H
#define __BSP_USART_H
#include "main.h"


void usart1_isr_callback_handler(uint8_t data);


void decoder_handler(void);

uint8_t bcc_check(const unsigned char *data, int len) ;
<<<<<<< HEAD


void parse_cmd_or_data(uint8_t *pddata);
void parse_copy_cmd_or_data_handler(uint8_t *pdata);

=======
>>>>>>> 9accb97395001de9c0844bb1d05a7c9ad6c06ca4


#endif 

