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

#if 0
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
	bool      decoder_copy_cmd_flag;
	uint8_t   rx_data[4];
	uint8_t   usData[12];


}MSG_T;

MSG_T   gl_tMsg; 
#endif 
//static void parse_cmd_or_data(uint8_t *pddata);
//static void parse_copy_cmd_or_data_handler(uint8_t *pdata);

/**********************************************************************
    *
    *Function Name:uint8_t bcc_check(const unsigned char *data, int len) 
    *Function: BCC????
    *Input Ref:NO
    *Return Ref:NO
    *
**********************************************************************/
uint8_t bcc_check(const unsigned char *data, int len) 
{
    unsigned char bcc = 0;
    for (int i = 0; i < len; i++) {
        bcc ^= data[i];
    }
    return bcc;
}


static void parse_cmd_or_data(uint8_t *pddata);
static void parse_copy_cmd_or_data_handler(uint8_t *pdata);

/**********************************************************************
    *
    *Function Name:uint8_t bcc_check(const unsigned char *data, int len) 
    *Function: BCC????
    *Input Ref:NO
    *Return Ref:NO
    *
**********************************************************************/
uint8_t bcc_check(const unsigned char *data, int len) 
{
    unsigned char bcc = 0;
    for (int i = 0; i < len; i++) {
        bcc ^= data[i];
    }
    return bcc;
}



/********************************************************************************
	**
	*Function Name:void usart1_isr_callback_handler(void)
	*Function :  this is receive data from mainboard.
	*Input Ref:NO
	*Return Ref:NO
	*
*******************************************************************************/
#if 0
void usart1_isr_callback_handler(uint8_t data)
{
   volatile static uint8_t rx_state;
   static UartRxFrame_t rx_frame;


   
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

		  if(gl_tMsg.usData[gl_tMsg.tx_counter_nums]==0xFE && gl_tMsg.tx_counter_nums == 0x02){

		    rx_state = 3;
		  }
		  else if(gl_tMsg.usData[gl_tMsg.tx_counter_nums]==0xFE && gl_tMsg.tx_counter_nums> 4){
		      rx_state = 2;
		  }
		 
     break;
			 
	 case 2:
		       gl_tMsg.tx_counter_nums++;
	           gl_tMsg.usData[gl_tMsg.tx_counter_nums]=data;
			 
	           rx_state = 0;
               gl_tMsg.rx_total_numbers = gl_tMsg.tx_counter_nums;

               gl_tMsg.decoder_copy_cmd_flag= false;
			   gl_tMsg.bcc_check_code = data;

               //wifi_semaphore_xtask();//display_board_xtask_notice();
                  /* 中断中必须使用 TX_NO_WAIT，且队列未创建完成前直接忽略 */
              
                   tx_queue_send(&g_usart1_rx_queue, &rx_frame, TX_NO_WAIT);
                

	 break;

	 case 3: //copy cmd 

	              gl_tMsg.tx_counter_nums++;
				  gl_tMsg.usData[gl_tMsg.tx_counter_nums]=data;
	              if(gl_tMsg.usData[gl_tMsg.tx_counter_nums]==0xFE && gl_tMsg.tx_counter_nums> 4){
		           rx_state = 4;
		          }

	 break;

	 case 4:  
		#if 0
			gl_tMsg.tx_counter_nums++;
			gl_tMsg.usData[gl_tMsg.tx_counter_nums]=data;
			rx_state = 0;
			gl_tMsg.rx_total_numbers = gl_tMsg.tx_counter_nums;
			gl_tMsg.decoder_copy_cmd_flag= true;

			gl_tMsg.bcc_check_code = data;

			wifi_semaphore_xtask();//display_board_xtask_notice();

		#else
			if (rx_frame.len < FRAME_MAX_LEN){
			rx_frame.data[rx_frame.len] = data; // 存入 BCC
			rx_frame.is_copy_cmd = 1;
			tx_queue_send(&g_usart1_rx_queue, &rx_frame, TX_NO_WAIT);
			}


		#endif 

	 break;

	 default:
	   rx_state =0;

	 break;

	 }

}
#else 
void usart1_isr_callback_handler(uint8_t data)
{
    static uint8_t rx_state = 0;
    static UartRxFrame_t rx_frame;

    switch (rx_state)
    {
        case 0:
            if (data == FRAME_HEADER) {
                rx_frame.len = 0;
                rx_frame.data[rx_frame.len] = data;
                rx_state = 1;
            }
            break;

        case 1:
            /* 防止异常干扰导致数组越界 */
		    rx_frame.len++;
            if (rx_frame.len >= FRAME_MAX_LEN) {
                rx_state = 0;
                break;
            }
            rx_frame.data[rx_frame.len] = data;

            if (data == FRAME_COPY_NUM && rx_frame.len == 2){ // 对应原 tx_counter_nums == 2
                rx_state = 3;
            } else if (data == FRAME_END_BYTE && rx_frame.len > 4){ // 对应原 tx_counter_nums > 4
                rx_state = 2;
            }
            break;

        case 2: // 接收普通帧的最后一个字节（BCC校验码）
            rx_frame.len++;
            if (rx_frame.len < FRAME_MAX_LEN) {
                rx_frame.data[rx_frame.len] = data; // 存入 BCC
                rx_frame.is_copy_cmd = 0;
                /* 中断中必须使用 TX_NO_WAIT，队列满则丢弃当前帧，绝不阻塞 */
                tx_queue_send(&g_usart1_rx_queue, &rx_frame, TX_NO_WAIT);
            }
            rx_state = 0;
            break;

        case 3: // copy cmd
            rx_frame.len++;
            if (rx_frame.len >= FRAME_MAX_LEN) {
                rx_state = 0;
                break;
            }
            rx_frame.data[rx_frame.len] = data;

            if (data == FRAME_END_BYTE && rx_frame.len > 4) {
                rx_state = 4;
            }
            break;

        case 4: // 接收 copy cmd 的最后一个字节（BCC校验码）
            rx_frame.len++;
            if (rx_frame.len < FRAME_MAX_LEN) {
                rx_frame.data[rx_frame.len] = data; // 存入 BCC
                rx_frame.is_copy_cmd = 1;
			    tx_queue_send(&g_usart1_rx_queue, &rx_frame, TX_NO_WAIT);
				
            }
            rx_state = 0;
            
            break;

        default:
            rx_state = 0;
            break;
    }
}





#endif 

#if 0
/**
  * @brief This function handles USART1 global interrupt 
  * @param
  * @retrval 
**/
<<<<<<< HEAD
void parse_cmd_or_data(uint8_t *pddata)
=======
static void parse_cmd_or_data(uint8_t *pddata)
>>>>>>> 9accb97395001de9c0844bb1d05a7c9ad6c06ca4
{
   
  
   switch(pddata[2]){
   	
	case 0x01: //power on or off
<<<<<<< HEAD
=======

	if(pddata[3] == 0x01){//power on
	    gon_t.on_step=0;
		gpro_t.g_power_flag = true;
	    power_on_led_handler();
		SendWifiData_Answer_Cmd(0x01,0x01);
	 
	}
	else{//power off 
	    gon_t.off_step = 0;
	    gpro_t.g_power_flag = false;
	    power_off_led_handler();
		SendWifiData_Answer_Cmd(0x01,0);
	   
	}
	break;

	case 0x02: //PTC 
	if(pddata[3] == 0x01){//ptc on
         
	     SendWifiData_Answer_Cmd(0x02,0x01); //close ptc 
		
	}
	else{//power off 
	      
		 SendWifiData_Answer_Cmd(0x02,0x0); //close ptc 
    }

	break;

	case 0x03://plasma
	if(pddata[3] == 0x01){//ptc on

	    gpro_t.g_plasma_flag = 1;
		LED_PLASMA_ON();
	   	
	    SendWifiData_Answer_Cmd(0x03,0x01); //close ptc 

	}
	else{//power off 
		   
	   gpro_t.g_plasma_flag = 0;
	   LED_PLASMA_OFF();
	   SendWifiData_Answer_Cmd(0x03,0x0); //close ptc 
				//tx_thread_sleep(2);
	}

	break;

	case 0x04://ultrasonic 
	if(pddata[3] == 0x01){//ptc on

	    SendWifiData_Answer_Cmd(0x04,0x01); //close ptc 
			
	}
   else{//power off 

	  SendWifiData_Answer_Cmd(0x04,0x0); //close ptc 
		
    }
    break;

	case 0x05: // link wifi cmd .
      

	break;

	case 0x07://AI comm turn on or turn off

      if(pddata[3]== 0x01 || pddata[3]==0x02){
         gpro_t.g_ai_flag = 1;
		 LED_KEY_AI_ON();
	     LED_PLASMA_ON();
	  }
	  else if(pddata[3]== 0){
          gpro_t.g_ai_flag = 0; 
		  LED_KEY_AI_OFF();

	  }

	break;

	case 0x08: //temperature of high warning.

		if(pddata[3] == 0x01){  //warning 
         
	      SendWifiData_Answer_Cmd(0x08,0x01);
		  

		}
		else if(pddata[3]== 0x0){ //close 

		
	    }
	break;

	case 0x09: //fan of default of warning.error

	if(pddata[3] == 0x01){  //warning 
       gpro_t.fan_warning_flag = true;
	   SMG_Display_Err(0x02);
	   SendWifiData_Answer_Cmd(0x09,0x01);
		

	}
	else if(pddata[3] == 0x0){ //close 

	  gpro_t.fan_warning_flag = false;
	  SendWifiData_Answer_Cmd(0x09,0);
	
	}

	break;

	case 0x0B://fan turn on or turn off
		if(pddata[3] == 0x01){//ptc on
			

		}
		else{//power off 
			
		}

	break;

	case 0x0C://高水位报警
		if(pddata[3] == 0x01){//ptc on

		 gpro_t.water_pos_warning_flag = true;
		 SendWifiData_Answer_Cmd(0x0C,0x01);
		 
 
		}
		else{//power off 
		 gpro_t.water_pos_warning_flag = false;
		 SendWifiData_Answer_Cmd(0x0C,0);
		}

	break;
>>>>>>> 9accb97395001de9c0844bb1d05a7c9ad6c06ca4

	if(pddata[3] == 0x01){//power on
	    gon_t.on_step=0;
		gpro_t.g_power_flag = true;
	    power_on_led_handler();
		SendWifiData_Answer_Cmd(0x01,0x01);
		tx_thread_sleep(2);
	 
	}
	else{//power off 
	    gon_t.off_step = 0;
	    gpro_t.g_power_flag = false;
	    power_off_led_handler();
		SendWifiData_Answer_Cmd(0x01,0);
		tx_thread_sleep(2);
	   
	}
	break;

	case 0x02: //PTC 
	if(pddata[3] == 0x01){//ptc on
         
	     SendWifiData_Answer_Cmd(0x02,0x01); //close ptc 
	     tx_thread_sleep(2);
		
	}
	else{//power off 
	      
		 SendWifiData_Answer_Cmd(0x02,0x0); //close ptc 
		 tx_thread_sleep(2);
    }

	break;

	case 0x03://plasma
	if(pddata[3] == 0x01){//ptc on

	    gpro_t.g_plasma_flag = 1;
		LED_PLASMA_ON();
	   	
	    SendWifiData_Answer_Cmd(0x03,0x01); //close ptc 
		tx_thread_sleep(2);
	}
	else{//power off 
		   
	   gpro_t.g_plasma_flag = 0;
	   LED_PLASMA_OFF();
	   SendWifiData_Answer_Cmd(0x03,0x0); //close ptc 
	   tx_thread_sleep(2);
	}

	break;

	case 0x04://ultrasonic 
	if(pddata[3] == 0x01){//ptc on

	    SendWifiData_Answer_Cmd(0x04,0x01); //close ptc 
		tx_thread_sleep(2);	
	}
   else{//power off 

	  SendWifiData_Answer_Cmd(0x04,0x0); //close ptc 
	  tx_thread_sleep(2);
    }
    break;

	case 0x05: // link wifi cmd .
      

	break;

	case 0x07://AI comm turn on or turn off

      if(pddata[3]== 0x01 || pddata[3]==0x02){
         gpro_t.g_ai_flag = 1;
		 LED_KEY_AI_ON();
	     LED_PLASMA_ON();
		 if(gpro_t.water_pos_warning_flag == false)LED_WATER_ON();
	  }
	  else if(pddata[3]== 0){
          gpro_t.g_ai_flag = 0; 
		  LED_KEY_AI_OFF();

	  }

	break;

	case 0x08: //temperature of high warning.

		if(pddata[3] == 0x01){  //warning 
         
	      SendWifiData_Answer_Cmd(0x08,0x01);
		  tx_thread_sleep(2);

		}
		else if(pddata[3]== 0x0){ //close 

		
	    }
	break;

	case 0x09: //fan of default of warning.error

	if(pddata[3] == 0x01){  //warning 
       gpro_t.fan_warning_flag = true;
	   SMG_Display_Err(0x02);
	   SendWifiData_Answer_Cmd(0x09,0x01);
	   tx_thread_sleep(2);

	}
	else if(pddata[3] == 0x0){ //close 

	  gpro_t.fan_warning_flag = false;
	  SendWifiData_Answer_Cmd(0x09,0);
	  tx_thread_sleep(2);
	}

	break;

	case 0x0B://fan turn on or turn off
		if(pddata[3] == 0x01){//ptc on
			

		}
		else{//power off 
			
		}

	break;

	case 0x0C://高水位报警
		if(pddata[3] == 0x01){//ptc on

		 gpro_t.water_pos_warning_flag = true;
		 SendWifiData_Answer_Cmd(0x0C,0x01);
		 tx_thread_sleep(2);
 
		}
		else{//power off 
		 gpro_t.water_pos_warning_flag = false;
		 SendWifiData_Answer_Cmd(0x0C,0);
		 tx_thread_sleep(2);
		}

	break;

	 case 0x11:
	   	
       if(pddata[3]== 0x01){

	      SendWifiData_Answer_Cmd(0x11,1);
		  tx_thread_sleep(2);	 
	    }
		else{
					
		}

	 break;


	// begin 0x1x ---cmd
	case 0x15: //传递三个参数 ---通知:1. ptc,2.plasma 3. ultrasonic 

	break;

   
	case 0x1A: //read sensor "DHT11" temperature and humidity value .
       if(pddata[4]==2){ //数据的长度是:2个字节
          gpro_t.humidity= pddata[5];
	      gpro_t.temperature = pddata[6];

       }

     break;
	


	case 0x1C: //time is hours,minutes,seconds value .

	if(pddata[4] == 0x03){ //has three reference . hours,minutes,seconds.

    }
	break;

	case 0x1E: //fan of speed is data 123435

	  gpro_t.g_fan_speed = pddata[5]; 
    break;


	case 0x1F: //link wifi is notice.--不是数据

	if(pddata[3] == 0x01){  // link wifi 

	
		SendWifiData_Answer_Cmd(0x1F,0x01);
		tx_thread_sleep(2);

	}
	else{ //don't link wifi 

	 
	    SendWifiData_Answer_Cmd(0x1F,0);
		tx_thread_sleep(2);

	}
    break;

	//begin 0x2x command or notice or data 

	case 0x20: //smart phone normal power on or off 
	    if(pddata[3] == 0x01){//power on
	        
		}
		else{//power off 
	

		}

    break;

	
   case 0x21: //APP smart phone Timer power on or off that App timer ---new .
	if(pddata[3]==0x01){ //power on by smart phone APP
		SendWifiData_Answer_Cmd(0x21,0x01);
		 tx_thread_sleep(2);
		
    }
	else if(pddata[3]==0x0){  //power off by smart phone APP
		
		SendWifiData_Answer_Cmd(0x21,0x0);
		tx_thread_sleep(2);
		   
	}

	break;


	//case 0x07:

     case 0x27 : //AI mode by smart phone of APP be control.
   
      if(pddata[3]== 0x01 || pddata[3]==0x02){
         gpro_t.g_ai_flag = 1;
	  }
	  else if (pddata[3]== 0){
          gpro_t.g_ai_flag = 0;  

	  }

	break;

	case 0x2A: //APP set up temperature data value at once open or close .

	break;

	case 0x2B: //APP set up timer timing value .
	

	break;

	case 0xFF:
		
	   // parse_copy_cmd_or_data_handler(pddata);

	break;

	
	}

	// begin 0x1x ---cmd
	case 0x15: //传递三个参数 ---通知:1. ptc,2.plasma 3. ultrasonic 

	break;

   
	case 0x1A: //read sensor "DHT11" temperature and humidity value .
       if(pddata[4]==2){ //数据的长度是:2个字节
          gpro_t.humidity= pddata[5];
	      gpro_t.temperature = pddata[6];

       }

     break;
	


	case 0x1C: //time is hours,minutes,seconds value .

	if(pddata[4] == 0x03){ //has three reference . hours,minutes,seconds.

    }
	break;

	case 0x1E: //fan of speed is data 123435

	if( pddata[5] < 34){
	
        

	}
	else if( pddata[5] < 67 &&  pddata[5] > 33){
	

	}
	else if(pddata[5] > 66){
	
	}
    break;


	case 0x1F: //link wifi is notice.--不是数据

	if(pddata[3] == 0x01){  // link wifi 

	
		SendWifiData_Answer_Cmd(0x1F,0x01);
		//tx_thread_sleep(2);

	}
	else{ //don't link wifi 

	 
	    SendWifiData_Answer_Cmd(0x1F,0);
		//tx_thread_sleep(2);

	}
    break;

	//begin 0x2x command or notice or data 

	case 0x20: //smart phone normal power on or off 
	    if(pddata[3] == 0x01){//power on
	        
		}
		else{//power off 
	

		}

    break;

	
   case 0x21: //APP smart phone Timer power on or off that App timer ---new .
	if(pddata[3]==0x01){ //power on by smart phone APP
		SendWifiData_Answer_Cmd(0x21,0x01);
		 //tx_thread_sleep(2);
		
    }
	else if(pddata[3]==0x0){  //power off by smart phone APP
		
		SendWifiData_Answer_Cmd(0x21,0x0);
		//tx_thread_sleep(2);
		   
	}

	break;


	//case 0x07:

     case 0x27 : //AI mode by smart phone of APP be control.
   
      if(pddata[3]== 0x01 || pddata[3]==0x02){
         gpro_t.g_ai_flag = 1;
	  }
	  else if (pddata[3]== 0){
          gpro_t.g_ai_flag = 0;  

	  }

	break;

	case 0x2A: //APP set up temperature data value at once open or close .

	break;

	case 0x2B: //APP set up timer timing value .
	

	break;

	case 0xFF:
		
	    parse_copy_cmd_or_data_handler(pddata);

	break;

	
	}

}

/**
* @brief receive copy cmd or data from mainboard .
* @note  处理 ACK 帧
* @param
* @return 
*
*/
static void parse_copy_cmd_or_data_handler(uint8_t *pdata)
{
    switch(pdata[3]){

        case 0x01:
				
			if(pdata[4] == 0x01){//power on

			  if(gpro_t.g_power_flag == true){


			  }
			  else{
			  	gon_t.on_step  =0;
		        gpro_t.g_power_flag = true;
				 power_on_led_handler();
			    
			  }
		
			}
			else if(pdata[4]==0 || pdata[4]==2){
			      if(gpro_t.g_power_flag == false){


				  }
				  else{
				  	gon_t.off_step =0;
			        gpro_t.g_power_flag = false;
					power_off_led_handler();
				    
				  }
              
		   }
	   break;

	   case 0x10:

	     	if(pdata[4] == 0x01){//power on
			
		     
	
			   

			}
			else if(pdata[4]==0){
		
          
	
			

			}


	   break;

	   case  0x02:
	   	
		if(pdata[4] == 0x01){//ptc on
		
			
			
		}
		else {
			
		
              
		 }

		

	   break;

	   case 0x03:
	   	
		if(pdata[4] == 0x01){//ptc on
			
			
			}
			else {
			

			}

	   break;

	   case 0x04:
	   	
		if(pdata[4]  == 0x01){//ptc on
			

		}
		else {
	
		}

	   break;

	   case 0x05://0x05
	   	
	      if(pdata[4]  ==1){
            
			  
   
		  }
	   
	  break;

	   case 0x0B://风扇打开或者关闭

		if(pdata[3] == 0x01){//
			

		}
		else{//power off 
			

		}

	   break;

	    case 0x19://两个小时,休息指令
	   	    if(pdata[3]== 0x01){
	   	
               
	       	 }
			 else{
	              
			}

	   break;


	   case 0x1C:

	       if(pdata[4]== 0x01){
	   	
                 
	       	 }
			 else{
	             
			}


	   break;
	   
	}
 
}
#endif 


#if 0
/**
* @brief receive copy cmd or data from mainboard .
* @note  处理 ACK 帧
* @param
* @return 
*
*/
void parse_copy_cmd_or_data_handler(uint8_t *pdata)
{
    switch(pdata[3]){

        case 0x01:
				
			if(pdata[4] == 0x01){//power on

			  g_cmd_retry.wait_ack_flag = false;

			  if(gpro_t.g_power_flag == true){

			  

			  }
			  else{
			  	
			  	gon_t.on_step  =0;
		        gpro_t.g_power_flag = true;
				power_on_led_handler();
			    
			  }
		
			}
			else if(pdata[4]==0 || pdata[4]==2){

			      g_cmd_retry.wait_ack_flag = false;
			      if(gpro_t.g_power_flag == false){


				  }
				  else{
				  	gon_t.off_step =0;
			        gpro_t.g_power_flag = false;
					power_off_led_handler();
				    
				  }
              
		   }
	   break;

	   case 0x10:

	     	if(pdata[4] == 0x01){//power on
			
		     
	
			   

			}
			else if(pdata[4]==0){
		
          
	
			

			}


	   break;

	   

	   case  0x02:
	   	
		if(pdata[4] == 0x01){//ptc on
		
			
			
		}
		else {
			
		
              
		 }

		

	   break;

	   case 0x03:
	   	
		if(pdata[4] == 0x01){//ptc on
			
			
			}
			else {
			

			}

	   break;

	   case 0x04:
	   	
		if(pdata[4]  == 0x01){//ptc on
			

		}
		else {
	
		}

	   break;

	   case 0x05://0x05
	   	
	      if(pdata[4]  ==1){
            
			  
   
		  }
	   
	  break;

	
        case 0x1C:

	       if(pdata[4]== 0x01){
	   	
                 
	       	 }
			 else{
	             
			}


	   break;
	   
	}
 
}
#endif 
/**
  * @brief This function handles USART1 global interrupt 
  * @param
  * @retrval 
**/
void decoder_handler(void)
{
  #if 0

	uint8_t check_bcc_code;
	check_bcc_code = bcc_check(gl_tMsg.usData,gl_tMsg.rx_total_numbers);
<<<<<<< HEAD
	if(check_bcc_code == gl_tMsg.bcc_check_code && gl_tMsg.decoder_copy_cmd_flag== false){
		parse_cmd_or_data(gl_tMsg.usData);
    }
	else if(check_bcc_code == gl_tMsg.bcc_check_code && gl_tMsg.decoder_copy_cmd_flag== true){

	   parse_copy_cmd_or_data_handler(gl_tMsg.usData);

	}
	#endif 
}
/********************************************************************************
	**
	*Function Name:
	*Function :  
	*Input Ref:NO
	*Return Ref:NO
	*
*******************************************************************************/

// 命令处理函数指针类型
typedef void (*cmd_handler_fn_t)(const uint8_t *pddata);

// 表驱动映射条目（存入 Flash，零 RAM 占用）
typedef struct {
    uint8_t          cmd;       // 命令字 (pddata[2])
    bool             auto_ack;  // true: 自动回传 SendWifiData_Answer_Cmd(cmd, pddata[3])
    cmd_handler_fn_t handler;   // 专属业务处理函数（若仅需自动应答可填 NULL）
} cmd_route_t;

// 统一应答辅助函数
static inline void send_ack_with_delay(uint8_t cmd, uint8_t param)
{
    SendWifiData_Answer_Cmd(cmd, param);
    tx_thread_sleep(2);
}

// 0x01: 开关机控制
static void on_cmd_power(const uint8_t *pddata)
{
    if (pddata[3] == 0x01) {
        gon_t.on_step = 0;
        gpro_t.g_power_flag = true;
        power_on_led_handler();
        send_ack_with_delay(0x01, 0x01);
    } else {
        gon_t.off_step = 0;
        gpro_t.g_power_flag = false;
        power_off_led_handler();
        send_ack_with_delay(0x01, 0x00);
    }
}

//0x02: PTC Control 
static void on_cmd_ptc(const uint8_t *pddata)
{
	if(pddata[3] == 0x01){//ptc on
			 
			 SendWifiData_Answer_Cmd(0x02,0x01); //close ptc 
			 tx_thread_sleep(2);
			
		}
		else{//power off 
			  
			 SendWifiData_Answer_Cmd(0x02,0x0); //close ptc 
			 tx_thread_sleep(2);
		}

}
// 0x03: 等离子 (Plasma) 控制
static void on_cmd_plasma(const uint8_t *pddata)
{
    if (pddata[3] == 0x01) {
        gpro_t.g_plasma_flag = 1;
        LED_PLASMA_ON();
        send_ack_with_delay(0x03, 0x01);
    } else {
        gpro_t.g_plasma_flag = 0;
        LED_PLASMA_OFF();
        send_ack_with_delay(0x03, 0x00);
    }
}

// 0x07: AI 模式控制
static void on_cmd_ai_mode(const uint8_t *pddata)
{
    if (pddata[3] == 0x01 || pddata[3] == 0x02) {
        gpro_t.g_ai_flag = 1;
        LED_KEY_AI_ON();
        LED_PLASMA_ON();
        if (gpro_t.water_pos_warning_flag == false) {
            LED_WATER_ON();
        }
    } else if (pddata[3] == 0x00) {
        gpro_t.g_ai_flag = 0;
        LED_KEY_AI_OFF();
    }
}

// 0x08: 高温报警（仅开启时回传 ACK）
static void on_cmd_high_temp_warn(const uint8_t *pddata)
{
    if (pddata[3] == 0x01) {
        send_ack_with_delay(0x08, 0x01);
    }
}

// 0x09: 风机故障报警
static void on_cmd_fan_warn(const uint8_t *pddata)
{
    if (pddata[3] == 0x01) {
        gpro_t.fan_warning_flag = true;
        SMG_Display_Err(0x02);
        send_ack_with_delay(0x09, 0x01);
    } else if (pddata[3] == 0x00) {
        gpro_t.fan_warning_flag = false;
        send_ack_with_delay(0x09, 0x00);
    }
}

// 0x0C: 高水位报警
static void on_cmd_water_warn(const uint8_t *pddata)
{
    if (pddata[3] == 0x01) {
        gpro_t.water_pos_warning_flag = true;
        send_ack_with_delay(0x0C, 0x01);
    } else {
        gpro_t.water_pos_warning_flag = false;
        send_ack_with_delay(0x0C, 0x00);
    }
}

// 0x11: 仅开启时应答,第二个显示板的命令
static void on_cmd_0x11(const uint8_t *pddata)
{
    if (pddata[3] == 0x01) {
        send_ack_with_delay(0x11, 0x01);
    }
}

// 0x1A: 接收 DHT11 温湿度数据
static void on_cmd_dht11_data(const uint8_t *pddata)
{
    if (pddata[4] == 2U) {
        gpro_t.humidity    = pddata[5];
        gpro_t.temperature = pddata[6];
    }
}

// 0x1E: 接收风速挡位数据
static void on_cmd_fan_speed(const uint8_t *pddata)
{
    gpro_t.g_fan_speed = pddata[5];
}

// 0x1F: 网络连接通知，是否连接到wifi
static void on_wifi_notice(const uint8_t *pddata)
{
   if(pddata[3] == 0x01){  // link wifi 

	
		SendWifiData_Answer_Cmd(0x1F,0x01);
		tx_thread_sleep(2);

	}
	else{ //don't link wifi 

	 
	    SendWifiData_Answer_Cmd(0x1F,0);
		tx_thread_sleep(2);

	} 


}

// 0x27: APP 端 AI 模式同步
static void on_cmd_app_ai_mode(const uint8_t *pddata)
{
    if (pddata[3] == 0x01 || pddata[3] == 0x02) {
        gpro_t.g_ai_flag = 1;
    } else if (pddata[3] == 0x00) {
        gpro_t.g_ai_flag = 0;
=======
	if(check_bcc_code == gl_tMsg.bcc_check_code){
		parse_cmd_or_data(gl_tMsg.usData);
>>>>>>> 9accb97395001de9c0844bb1d05a7c9ad6c06ca4
    }
}



// 命令路由总表（所有未实现功能的预留指令如 0x05/0x0B/0x15/0x1C/0x20/0x2A/0x2B 可暂不占表，后续随用随加）
static const cmd_route_t k_cmd_routes[] = {
    // cmd   auto_ack   handler
    { 0x01,  false,     on_cmd_power          }, // 开关机
    { 0x02,  true,      NULL                  }, // PTC（自动原样回传 ACK）
    { 0x03,  false,     on_cmd_plasma         }, // 等离子
    { 0x04,  true,      NULL                  }, // 超声波（自动原样回传 ACK）
    { 0x07,  false,     on_cmd_ai_mode        }, // AI 模式
    { 0x08,  false,     on_cmd_high_temp_warn }, // 高温报警
    { 0x09,  false,     on_cmd_fan_warn       }, // 风机故障
    { 0x0C,  false,     on_cmd_water_warn     }, // 高水位报警
    { 0x11,  false,     on_cmd_0x11           }, // 0x11 指令
    { 0x1A,  false,     on_cmd_dht11_data     }, // 温湿度数据
    { 0x1E,  false,     on_cmd_fan_speed      }, // 风速数据
    { 0x1F,  true,      NULL                  }, // Wi-Fi 连接通知（自动原样回传 ACK）
    { 0x21,  true,      NULL                  }, // APP 定时开关机（自动原样回传 ACK）
    { 0x27,  false,     on_cmd_app_ai_mode    }, // APP AI 模式同步
};

// 极简的协议分发入口（以后新增任何协议指令，这个函数永远不用改！）
void parse_cmd_or_data(uint8_t *pddata)
{
    if (pddata == NULL) return;

    uint8_t cmd = pddata[2];
    const uint8_t table_len = (uint8_t)(sizeof(k_cmd_routes) / sizeof(k_cmd_routes[0]));

    for (uint8_t i = 0U; i < table_len; i++) 
    {
        if (k_cmd_routes[i].cmd == cmd) 
        {
            // 1. 执行专属业务处理函数
            if (k_cmd_routes[i].handler != NULL) {
                k_cmd_routes[i].handler(pddata);
            }
            // 2. 如果配置了自动应答，统一回传 ACK
            if (k_cmd_routes[i].auto_ack) {
                send_ack_with_delay(cmd, pddata[3]);
            }
            return;
        }
    }
}


/********************************************************************************
	**
	*Function Name: 定义应答映射表结构与独立处理函数
	*Function :  
	*Input Ref:NO
	*Return Ref:NO
	*
*******************************************************************************/
// 应答处理函数指针类型
typedef void (*ack_handler_fn_t)(const uint8_t *pdata);


// 紧凑型应答路由条目（8字节对齐，零警告）
typedef struct {
    uint8_t          orig_cmd;     // 应答对应的原命令字 (pdata[3])
    uint8_t          reserved[3];  // 显式对齐填充，消除 -Wpadded 警告
    ack_handler_fn_t handler;      // 专属状态同步函数
} ack_route_t;

// 0x01: 开关机状态应答处理
static void on_ack_power(const uint8_t *pdata)
{
    uint8_t state = pdata[4];

    if (state == 0x01U) 
    {
        // 主板确认已开机：若本地尚未切换，则同步切换为开机状态
        if (gpro_t.g_power_flag == false) {
            gon_t.on_step = 0;
            gpro_t.g_power_flag = true;
            power_on_led_handler();
        }
    } 
    else if ((state == 0x00U) || (state == 0x02U)) 
    {
        // 主板确认已关机（含倾倒拒绝开机）：若本地为开机，则强制同步为关机
        if (gpro_t.g_power_flag == true) {
            gon_t.off_step = 0;
            gpro_t.g_power_flag = false;
            power_off_led_handler();
        }
    }
}

// 预留扩展处理函数示例（后续哪条指令需要同步状态，取消注释并实现即可）：
// static void on_ack_ptc(const uint8_t *pdata)        { ... }
// static void on_ack_plasma(const uint8_t *pdata)     { ... }
// static void on_ack_ultrasonic(const uint8_t *pdata) { ... }
// static void on_ack_wifi(const uint8_t *pdata)       { ... }
// static void on_ack_0x10(const uint8_t *pdata)       { ... }
// static void on_ack_time(const uint8_t *pdata)       { ... }

// 应答路由总表（存入 Flash，目前仅 1 条有效业务，仅占 8 字节 Flash；后续随用随加）
static const ack_route_t k_ack_routes[] = {
    { 0x01U, {0}, on_ack_power      }, // 开关机应答
    // { 0x02U, {0}, on_ack_ptc        }, // 预留：PTC 应答
    // { 0x03U, {0}, on_ack_plasma     }, // 预留：等离子应答
    // { 0x04U, {0}, on_ack_ultrasonic }, // 预留：超声波应答
    // { 0x05U, {0}, on_ack_wifi       }, // 预留：Wi-Fi 配网应答
    // { 0x10U, {0}, on_ack_0x10       }, // 预留：0x10 应答
    // { 0x1CU, {0}, on_ack_time       }, // 预留：时间同步应答
};

void parse_copy_cmd_or_data_handler(uint8_t *pdata)
{
    if (pdata == NULL) {
        return;
    }

    uint8_t orig_cmd = pdata[3]; // 获取应答对应的原命令字

    // 1. 通用逻辑：只要收到当前等待命令的应答，统一取消 200ms 重发监控（适配所有按键）
    if (g_cmd_retry.wait_ack_flag && (orig_cmd == g_cmd_retry.cmd)) {
        g_cmd_retry.wait_ack_flag = false;
        g_cmd_retry.retry_count   = 0U;
    }

    // 2. 遍历紧凑路由表，匹配到对应原命令字后执行专属同步函数
    const uint8_t table_len = (uint8_t)(sizeof(k_ack_routes) / sizeof(k_ack_routes[0]));

    for (uint8_t i = 0U; i < table_len; i++) 
    {
        if (k_ack_routes[i].orig_cmd == orig_cmd) 
        {
            if (k_ack_routes[i].handler != NULL) {
                k_ack_routes[i].handler(pdata);
            }
            return;
        }
    }
}





