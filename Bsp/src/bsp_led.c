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
<<<<<<< HEAD
   LED_WATER_ON();
   LED_HUM_ON();  //2026-12-16
   LED_PWR_ON();//2026-12-16
=======
   LED_WATER_INDICATE_ON();
   if(gpro_t.water_pos_warning_flag == 1){
       LED_WATER_FULL_ON();
   }
   else LED_WATER_FULL_OFF();
  
>>>>>>> 9accb97395001de9c0844bb1d05a7c9ad6c06ca4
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
<<<<<<< HEAD
	 LED_WATER_OFF();
	 LED_HUM_OFF();    //2026-12-16
	 LED_PWR_OFF();    //2026-12-16
  
=======
   //water pos led 
      LED_WATER_INDICATE_OFF();
      LED_WATER_FULL_OFF();
>>>>>>> 9accb97395001de9c0844bb1d05a7c9ad6c06ca4
  
 
}

/**
*@brief:  
*@param:
*@notice
**/
void water_full_led_blink(void)
{
<<<<<<< HEAD

   if(gpro_t.water_pos_warning_flag == false) return ;

      if(gpro_t.gTimer_water_led_blink > 0){
		    gpro_t.gTimer_water_led_blink =0;
			LED_WATER_FULL_TOGGLE();
      }
  

=======
   if(gpro_t.water_pos_warning_flag == true){

        if(gpro_t.gTimer_water_led_blink > 0){
		    gpro_t.gTimer_water_led_blink =0;
			LED_WATER_FULL_TOGGLE();


		}

   }
   else{
     LED_WATER_FULL_OFF();

   }
>>>>>>> 9accb97395001de9c0844bb1d05a7c9ad6c06ca4
}
/**
*@brief:  
*@param:
*@notice
**/


<<<<<<< HEAD
=======

/**
*@brief:  water of detected display led
*@param:
*@notice
**/
>>>>>>> 9accb97395001de9c0844bb1d05a7c9ad6c06ca4





