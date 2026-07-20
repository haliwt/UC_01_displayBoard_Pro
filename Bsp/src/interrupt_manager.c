#include "bsp.h"


/**
  * @brief	:  
  * @note	: timer 17 is 10ms .
  * @param	 None
  * @retval  None
**/
void tim17_10ms_tick_handler(void)
{

  volatile static uint8_t cnt100 =0,cnt1000,cnt1m=0,cnt20ms=0;

  volatile static uint8_t c100ms;
       

	

	if(++cnt100 >=10){ //10* 10 = 100ms .
		cnt100 =0;


        if(++cnt1000> 9){ // 100ms *10 =1000ms=1s 
			cnt1000 = 0;
			

			

	        gpro_t.gTimer_water_led_blink++;




		} 

	}

}






