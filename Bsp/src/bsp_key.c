#include "bsp.h"




<<<<<<< HEAD
cmd_retry_t g_cmd_retry = {0};


=======
>>>>>>> 9accb97395001de9c0844bb1d05a7c9ad6c06ca4
/**
*
*@brief  key of power
*@notice
*@param
*
**/
#if 0
void key_power_short_handler(void)
{
 
<<<<<<< HEAD
 // 1. 无论是开还是关，都要响一下蜂鸣器并翻转状态，直接提到最前面
=======
	  // 1. 无论是开还是关，都要响一下蜂鸣器并翻转状态，直接提到最前面
>>>>>>> 9accb97395001de9c0844bb1d05a7c9ad6c06ca4

   // 2. 根据翻转后的最新状态，决定执行开机动作还是关机动作
	if (gpro_t.g_power_flag ==false) 
	{ 
	    // 最新状态为 true，说明刚刚执行了“开机”翻转
	   gon_t.on_step=0;
	   SendWifiData_To_Cmd(0x01,0x01);
<<<<<<< HEAD
	   tx_thread_sleep(2);
=======
>>>>>>> 9accb97395001de9c0844bb1d05a7c9ad6c06ca4
	
    }
	else 
	{ 
	    // 最新状态为 false，说明刚刚执行了“关机”翻转
	     gon_t.off_step=0;
	     SendWifiData_To_Cmd(0x01,0);
<<<<<<< HEAD
         tx_thread_sleep(2);
=======
      
>>>>>>> 9accb97395001de9c0844bb1d05a7c9ad6c06ca4
	}

}
#else
void key_power_short_handler(void)
{
    uint8_t target_param;

    // 1. 根据当前状态决定发送开机(0x01)还是关机(0x00)指令
    if (gpro_t.g_power_flag == false) 
    { 
        gon_t.on_step = 0;
        target_param = 0x01;
    }
    else 
    { 
        gon_t.off_step = 0;
        target_param = 0x00;
    }

    // 2. 立即发送第 1 次
    SendWifiData_To_Cmd(0x01, target_param);
    tx_thread_sleep(2);

    // 3. 记录状态，开启 1s 超时重发监控
    g_cmd_retry.cmd            = 0x01; //POWER Command 
    g_cmd_retry.param          = target_param;
    g_cmd_retry.retry_count    = 1;              // 已经发送了第 1 次
    g_cmd_retry.last_send_tick = tx_time_get();  // 记录当前系统时间
    g_cmd_retry.wait_ack_flag  = true;           // 开始等待应答
}
#endif 

/**
*
	*@brief   waiting for main board ansower 
	*@notice
	*@param
*
**/
void cmd_retry_process(void)
{
    // 没有在等待应答，直接退出--应答OK
    if (g_cmd_retry.wait_ack_flag == false) {
        return;
    }

    // 判断是否超过  200ms (假设 ThreadX 时钟节拍为 10ms/tick，20 ticks =200ms )
    if((tx_time_get() - g_cmd_retry.last_send_tick) >= 20) 
    {
        if (g_cmd_retry.retry_count == 1) 
        {
            // 第 1 次发送后过 200ms 未收到应答，执行第 2 次发送
            SendWifiData_To_Cmd(g_cmd_retry.cmd, g_cmd_retry.param);
            tx_thread_sleep(2);

            g_cmd_retry.retry_count = 2;      // 标记已发送第 2 次
            g_cmd_retry.wait_ack_flag = false; // 发送完第二次后直接结束任务，不再继续重发
        }
        else 
        {
            // 防御性清零，结束状态
            g_cmd_retry.wait_ack_flag = false;
        }
    }
}

/**
*
*@brief is set timer module 
*@notice
*@param
*
**/
void key_power_long_handler(void)
{
   
}

/**
*
*@brief 
*@notice
*@param
*
**/

void key_ai_short_handler(void)
{
    
	gpro_t.g_ai_flag = !gpro_t.g_ai_flag;

	
	if(gpro_t.g_ai_flag ==true){
		LED_KEY_AI_ON();
	}
	else{
		LED_KEY_AI_OFF();
	}

	SendData_Set_Command(0x07,gpro_t.g_ai_flag);//if not open plasma and TEC 
	tx_thread_sleep(2);
}
/**
*
*@brief  fan is dec press.
*@notice
*@param
*
**/

void key_ai_short_handler(void)
{

   gpro_t.g_ai_flag = !gpro_t.g_ai_flag;
   if(gpro_t.g_ai_flag ==true)LED_KEY_AI_ON();
   else LED_KEY_AI_OFF();
  
   SendData_Set_Command(0x07,gpro_t.g_ai_flag);
		    
    

}
/**
*
*@brief 
*@notice
*@param
*
**/
void key_fan_short_handler(void)
{
   
<<<<<<< HEAD
      if(gpro_t.g_ai_flag == true) return;

      gpro_t.g_fan_speed++;
      if (gpro_t.g_fan_speed > 3) {
         gpro_t.g_fan_speed= 1; // 确保异常时能正确恢复到 1 档
        
      }
	   SendWifiData_To_Data(0x1E,gpro_t.g_fan_speed);
	   tx_thread_sleep(2);
=======
   if(gpro_t.g_ai_flag == true ) return;
   
 
	  gpro_t.g_fan_speed++;
      if (gpro_t.g_fan_speed > 3) {
         gpro_t.g_fan_speed= 1; // 确保异常时能正确恢复到 1 档
         SendWifiData_To_Data(0x1E,gpro_t.g_fan_speed);
      }
	
>>>>>>> 9accb97395001de9c0844bb1d05a7c9ad6c06ca4

 }
   
/**
*
*@brief 
*@notice
*@param
*
**/
void key_plasma_short_handler(void)
{ 
<<<<<<< HEAD


=======
>>>>>>> 9accb97395001de9c0844bb1d05a7c9ad6c06ca4
   if(gpro_t.g_ai_flag == true) return;
   
   gpro_t.g_plasma_flag = !gpro_t.g_plasma_flag;
   if(gpro_t.g_plasma_flag ==true)LED_PLASMA_ON();
   else{
      LED_PLASMA_OFF();
   }
   SendData_Set_Command(0x03, gpro_t.g_plasma_flag);
<<<<<<< HEAD
   tx_thread_sleep(2);

}
 
=======
 }
>>>>>>> 9accb97395001de9c0844bb1d05a7c9ad6c06ca4
/**
*
*@brief 
*@notice
*@param
*
**/
void ai_module_hanlder(void)
{
   if(gpro_t.g_ai_flag == true){
    
	  LED_FAN_ON();
      LED_PLASMA_ON();
      LED_KEY_AI_ON();
	  if(gpro_t.water_pos_warning_flag == false)LED_WATER_ON();

   }
   else{

     LED_KEY_AI_OFF();
	 

   }

 }
<<<<<<< HEAD
/**
*
*@brief  关闭制冷片--按键
*@notice 已经检查水位的显示，如果水位已经满--LED 闪烁。
*@param
*
**/
void key_water_short_handler(void)
{
     
	 if(gpro_t.g_ai_flag == true) return;
	  
	  gpro_t.g_tec_flag = !gpro_t.g_tec_flag;
	  if(gpro_t.g_tec_flag ==true && gpro_t.water_pos_warning_flag == false){

		LED_WATER_ON();
		
	  }
	  else if(gpro_t.water_pos_warning_flag == false){
		 LED_WATER_OFF();
	  }

	  if(gpro_t.water_pos_warning_flag == false){

	     SendData_Set_Command(0x0E, gpro_t.g_tec_flag);//TEC is open or close
	     tx_thread_sleep(2);
	  }
	  
	
}

=======
>>>>>>> 9accb97395001de9c0844bb1d05a7c9ad6c06ca4


