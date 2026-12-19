#include "bsp.h"




/**
*@brief:  
*@param:
*@notice
**/
void power_on_led_handler(void)
{
   LED_POWER_ON();
   LED_FAN_ON();
   LED_PLASMA_ON();
   LED_KEY_AI_ON();
   LED_WATER_ON();
   LED_HUM_ON();  //2026-12-16
   LED_PWR_ON();//2026-12-16
}
/**
*@brief:  
*@param:
*@notice
**/
void power_off_led_handler(void)
{
	 LED_POWER_OFF();
	 LED_FAN_OFF();
	 LED_PLASMA_OFF();
	 LED_KEY_AI_OFF();
	 LED_WATER_OFF();
	 LED_HUM_OFF();    //2026-12-16
	 LED_PWR_OFF();    //2026-12-16
  
  
 
}

/**
*@brief:  
*@param:
*@notice
**/
void water_full_led_blink(void)
{

   if(gpro_t.water_pos_warning_flag == false) return ;

      if(gpro_t.gTimer_water_led_blink > 0){
		    gpro_t.gTimer_water_led_blink =0;
			LED_WATER_FULL_TOGGLE();
      }
  

}
/**
*@brief:  
*@param:
*@notice
**/







