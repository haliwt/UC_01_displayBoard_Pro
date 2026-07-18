#include "bsp.h"

// 为协议中的魔术字节定义常量，提高可读性
#define FRAME_HEADER        0x5A        //receive mainboard board header  
#define FRAME_NUM           0x10          //main deviece number is 0x10 
#define FRAME_OLD_NUM       0x01          //older version device NUM
#define FRAME_ACK_NUM       0x80          //new version from main answer singnal 0x80 new version . 
#define FRAME_END_BYTE              0xFE
#define DATA_FRAME_TYPE_INDICATOR   0x0F
#define FRAME_COPY_NUM              0xFF   //this is older version .

#define ACK_SUCCESS 0x00U
#define ACK_FAILURE 0x01U


typedef struct Msg
{
    
    uint8_t   tx_counter_nums;
    uint8_t   bcc_check_code;
	uint8_t   check_code_hex;
    uint8_t   receive_data_length;
    uint8_t   data_length;
	uint8_t   rc_data_length;
	uint8_t   total_data_length;
	uint8_t   rx_total_numbers;
	uint8_t   rx_data[4];
	uint8_t   usData[12];


}MSG_T;

MSG_T   gl_tMsg; 


/********************************************************************************
	**
	*Function Name:void usart1_isr_callback_handler(void)
	*Function :  this is receive data from mainboard.
	*Input Ref:NO
	*Return Ref:NO
	*
*******************************************************************************/
void usart1_isr_callback_handler(uint8_t data)
{
   volatile static uint8_t rx_state;
	switch(rx_state){

	 case 0:
		if(data == FRAME_HEADER){
			gl_tMsg.tx_counter_nums=0;
			gl_tMsg.usData[gl_tMsg.tx_counter_nums]=data;
			
			rx_state =1;

		}
		else{
		   rx_state =0;

		}
	 break;

	 case 1:
			gl_tMsg.tx_counter_nums++;
			gl_tMsg.usData[gl_tMsg.tx_counter_nums]=data;

	        if(gl_tMsg.usData[gl_tMsg.tx_counter_nums]== FRAME_NUM ){
			 
				 rx_state = 2;
			 }
			 else{
				rx_state = 0;
				
             }

	 break;

	 case 2:
	 
		   gl_tMsg.tx_counter_nums++;
           gl_tMsg.usData[gl_tMsg.tx_counter_nums]=data;
		   
		  if(gl_tMsg.usData[gl_tMsg.tx_counter_nums]==0xFE && gl_tMsg.tx_counter_nums> 4){
		      rx_state = 3;
		  }
		 
     break;
			 
	 case 3:
		       gl_tMsg.tx_counter_nums++;
	           gl_tMsg.usData[gl_tMsg.tx_counter_nums]=data;
			 
	           rx_state = 0;
               gl_tMsg.rx_total_numbers = gl_tMsg.tx_counter_nums;


			   gl_tMsg.bcc_check_code = data;

               wifi_semaphore_xtask();//display_board_xtask_notice();

	 break;

	 default:
	   rx_state =0;

	 break;

	 }

}

/**
  * @brief This function handles USART1 global interrupt 
  * @param
  * @retrval 
**/

void usart1_protocol_state_machine(uint8_t *pdata)
{


}

/**
  * @brief This function handles USART1 global interrupt 
  * @param
  * @retrval 
**/
void decoder_handler(void)
{
    uint8_t check_bcc_code;
	check_bcc_code = bcc_check(gl_tMsg.usData,gl_tMsg.rx_total_numbers);
	if(check_bcc_code == gl_tMsg.bcc_check_code){
		usart1_protocol_state_machine(gl_tMsg.usData);
    }
}


