#include "bsp.h"

#define KEY_POWER_SHORT  (1 << 0)
#define KEY_POWER_LONG   (1 << 1)

#define KEY_FAN_SHORT     (1 << 2)
#define KEY_FAN_LONG      (1 << 3)

#define KEY_PLASMA_SHORT   (1 << 4)
#define KEY_PLASMA_LONG     (1 << 5)

#define KEY_AI_SHORT   (1 << 6)
#define KEY_AI_LONG    (1 << 7)

#define  KEY_WATER_SHORT    (1<<8)



#define STACK_SIZE_KEY  512//256//512//1792//3072//2048//1024//896//768
#define STACK_SIZE_DECODER  512//512//512//256
#define STACK_SIZE_UI    1024//1536//1536//1024//256
#define STACK_SIZE_EVENT  512





//#define  TX_TIMER_THREAD_STACK_SIZE   128

static TX_THREAD s_decoder_thread;
static TX_THREAD s_key_thread;
static TX_THREAD s_ui_thread; //thread_ui
static TX_THREAD s_key_event_thread; //s-> static 

TX_EVENT_FLAGS_GROUP key_event;

TX_QUEUE g_usart1_rx_queue;
static ULONG g_usart1_queue_mem[QUEUE_DEPTH * TX_4_ULONG];

/* 定义信号量 */
//TX_SEMAPHORE wifi_semaphore;
//TX_TIMER buzzer_timer; // 定时器控制块，仅占用几十字节内存

//TX_TIMER beep_timer;
	
__attribute__((aligned(8))) static UCHAR s_ui_stack[STACK_SIZE_UI];
__attribute__((aligned(8))) static UCHAR s_decoder_stack[STACK_SIZE_DECODER];
__attribute__((aligned(8))) static UCHAR s_key_stack[STACK_SIZE_KEY];
__attribute__((aligned(8))) static UCHAR s_key_event_stack[STACK_SIZE_EVENT];


static void decoder_thread_entry(ULONG thread_input);
static void key_thread_entry(ULONG thread_input);
static void ui_thread_entry(ULONG thread_input);
static void key_event_thread_entry(ULONG thread_input);
/* 定时器回调函数 */
//void my_timer_callback(ULONG input);


uint8_t entry_ui_counter,entry_key_counter,entry_key_event_counter;


#if DEBUG_ENABLE



static void debug_stack_ui_check(void);

static void debug_stack_key_check(void);

static void debug_stack_decoder_check(void);

static void debug_stack_key_event_check(void);

volatile ULONG unused_ui,unused_key,unused_decoder,unused_event ;


#endif 

/*
*********************************************************************************************************
*	函 数 名: tx_application_define
*	功能说明: ThreadX专用的任务创建，通信组件创建函数
*	形    参: first_unused_memory  未使用的地址空间
*	返 回 值: 无
*********************************************************************************************************
*/
void tx_application_define(void *first_unused_memory)
{

     #if DEBUG_ENABLE
    /* 2. 只有当 stack_msg_pro 是全局定义的静态数组时，这样写才有效 */
    memset(s_ui_stack, 0xEF, sizeof(stack_ui_pro));
    memset(s_key_stack, 0xEF, sizeof(stack_key_pro));
	memset(s_decoder_stack, 0xEF, sizeof(stack_decoder_pro));
	memset(s_key_event_stack, 0xEF, sizeof(stack_key_event));
    #endif 

    /* 3. 注册堆栈错误回调（推荐保持） */
 
    /* 强校验：确保结构体大小严格等于 4 个 ULONG (16 字节)，防止跨线程拷贝越界 */
   // if (sizeof(UartRxFrame_t) != (TX_4_ULONG * sizeof(ULONG))) {
     //   return TX_SIZE_ERROR;
   // }

    /* 创建信号量 */
     //  tx_semaphore_create(&wifi_semaphore, "WifiSemaphore", 0);

	  
	   tx_queue_create(&g_usart1_rx_queue, 		 			//队列控制块指针
					   "USART1 RX Queue",		   			//队列名称（调试可见）
					   TX_4_ULONG,				   			//单条消息大小：4 个 ULONG（16 字节）
						(VOID *)g_usart1_queue_mem, 		//队列存储区首地址（ULONG 数组天然 4 字节对齐）
						sizeof(g_usart1_queue_mem)); 		//队列存储区总字节数（128 字节）

	   tx_event_flags_create(&key_event, "key_event");
	   
	/**************创建启动任务*********************/
    tx_thread_create(&s_key_thread,                     /* 任务控制块地址 */   
                       "KeyPro",                      	/* 任务名 */
                       key_thread_entry,                /* 启动任务函数地址 */
                       0,                             	/* 传递给任务的参数 */
                       s_key_stack,                 	/* 堆栈基地址 */
                       STACK_SIZE_KEY,                	/* 堆栈空间大小 */  
                       0,                             	/* 任务优先级*/
                       0,                             	/* 任务抢占阀值 */
                       TX_NO_TIME_SLICE,              	/* 不开启时间片 */
                       TX_AUTO_START);                	/* 创建后立即启动 */
   	   
	/**************创建统计任务*********************/
    tx_thread_create(&s_decoder_thread,                     /* 任务控制块地址 */    
                       "DecoderPro",                        /* 任务名 */
                       decoder_thread_entry,                /* 启动任务函数地址 */
                       0,                                   /* 传递给任务的参数 */
                       s_decoder_stack,                     /* 堆栈基地址 */
                       STACK_SIZE_DECODER,                  /* 堆栈空间大小 */  
                       2,                                   /* 任务优先级*/
                       2,                                   /* 任务抢占阀值 */
                       TX_NO_TIME_SLICE,                    /* 不开启时间片 */
                       TX_AUTO_START);                      /* 创建后立即启动 */


				   

    tx_thread_create(&s_ui_thread,                       /* 任务控制块地址 */    
                       "UiPro",                          /* 任务名 */
                       ui_thread_entry,                  /* 启动任务函数地址 */
                       0,                                /* 传递给任务的参数 */
                       s_ui_stack,                       /* 堆栈基地址 */
                       STACK_SIZE_UI,                    /* 堆栈空间大小 */  
                       3,                                /* 任务优先级*/
                       3,                                /* 任务抢占阀值 */
                       TX_NO_TIME_SLICE,                 /* 不开启时间片 */
                       TX_AUTO_START);                   /* 创建后立即启动 */

					   
    tx_thread_create(&s_key_event_thread,           /* 任务控制块地址 */    
                       "EventPro",                  /* 任务名 */
                       key_event_thread_entry,      /* 启动任务函数地址 */
                       0,                           /* 传递给任务的参数 */
                       s_key_event_stack,           /* 堆栈基地址 */
                       STACK_SIZE_EVENT,            /* 堆栈空间大小 */  
                       1,                           /* 任务优先级*/
                       1,                           /* 任务抢占阀值 */
                       TX_NO_TIME_SLICE,            /* 不开启时间片 */
                       TX_AUTO_START);              /* 创建后立即启动 */

}

/**
 * @brief  :  static void vTaskStart(void *pvParameters
 * @note    
 * @param   None
 * @retval  None
 */
 static void decoder_thread_entry(ULONG thread_input)
{

   UartRxFrame_t frame;
   (void)thread_input;  /* 消除未使用的参数警告 */
    uint8_t calc_bcc;
    uint8_t recv_bcc;
  
	while(1)
    {
      #if 0
       // 阻塞等待 ISR 投递
      if(tx_semaphore_get(&wifi_semaphore, TX_WAIT_FOREVER) == TX_SUCCESS)
      {
          
		  decoder_handler() ;
		    
       }
	  #else
	   /* 阻塞等待串口帧，不占用 CPU */
		if(tx_queue_receive(&g_usart1_rx_queue, &frame, TX_WAIT_FOREVER) == TX_SUCCESS)
		{
			/* 保持与你原代码完全一致的校验范围（前 len 个字节异或，第 len 个字节为 BCC） */
			calc_bcc = bcc_check(frame.data, frame.len);
			recv_bcc = frame.data[frame.len];

			if (calc_bcc == recv_bcc)
			{
				if (frame.is_copy_cmd == 0) {
					parse_cmd_or_data(frame.data);
				} 
				else {
					parse_copy_cmd_or_data_handler(frame.data);
				}
			}
		}


        }
     #endif 
}
/**
  * @brief	:  static void vTaskStart(void *pvParameters
  * @note	 
  * @param	 None
  * @retval  None
  */
 static void ui_thread_entry(ULONG thread_input)
 {
   (void)thread_input;  /* 消除未使用的参数警告 */
  
  
   while(1){

    power_on_off_handler();
	cmd_retry_process();

    LL_IWDG_ReloadCounter(IWDG);//IWDG_ReloadCounter();
    entry_ui_counter++;
	
#if DEBUG_ENABLE
	 debug_stack_ui_check();
#endif 
	tx_thread_sleep(1);//10ms * 1 = 10ms  
	
    } 
}

/**
  * @brief	:  
  * @note	 
  * @param	 None
  * @retval  None
**/
 static void key_thread_entry(ULONG thread_input)
 {
   (void)thread_input;  /* 消除未使用的参数警告 */

    static uint16_t ai_cnt = 0;
    static uint16_t fan_cnt = 0;
    static uint16_t plasma_cnt = 0;
    static uint16_t power_cnt = 0;
	static uint16_t  water_cnt  =0 ;
    static uint16_t  water_pump_on_f;
	
    const uint16_t LONG_PRESS_TIME = 40;   // 300 * 10ms = 3000ms
  
  
 
   while(1){

   // 物理层扫描
    if(KEY_POWER_VALUE() == KEY_DOWN){ //power key
	  power_cnt++;
      if(power_cnt == LONG_PRESS_TIME  && gpro_t.g_power_flag == true){
            tx_event_flags_set(&key_event, KEY_POWER_LONG, TX_OR);
      }
    }
	else if(power_cnt > 0 && KEY_POWER_VALUE() == KEY_UP){
	    if(power_cnt < LONG_PRESS_TIME)
	      tx_event_flags_set(&key_event, KEY_POWER_SHORT, TX_OR);

	    power_cnt = 0;

	}
	else if(KEY_AI_VALUE() == KEY_DOWN && gpro_t.g_power_flag == true){// == 1 && gpro_t.g_power_flag ==1){ //key mode

	   	ai_cnt++;
	    if(ai_cnt == LONG_PRESS_TIME  ){
			tx_event_flags_set(&key_event, KEY_AI_LONG, TX_OR);
	       
	    }
	   	
    }
	else  if(ai_cnt > 0 && KEY_AI_VALUE() == KEY_UP ){
		if(ai_cnt < LONG_PRESS_TIME){
            tx_event_flags_set(&key_event, KEY_AI_SHORT, TX_OR);
		}
		
        ai_cnt = 0;

	}
    else if (KEY_FAN_VALUE() == KEY_DOWN  && gpro_t.g_power_flag == true && gpro_t.g_ai_flag == false){ //up key
		  fan_cnt++;
        if(fan_cnt == LONG_PRESS_TIME){
            tx_event_flags_set(&key_event, KEY_FAN_LONG, TX_OR);
        }
	   	

	}
	else if(fan_cnt > 0 && (KEY_FAN_VALUE() == KEY_UP)){
         if(fan_cnt < LONG_PRESS_TIME){
           tx_event_flags_set(&key_event, KEY_FAN_SHORT, TX_OR);
         }

         fan_cnt = 0;
	}
	else if (KEY_PLASMA_VALUE() == KEY_DOWN && gpro_t.g_power_flag == true && gpro_t.g_ai_flag == false){ //dwon key
		
		  plasma_cnt++;
          if(plasma_cnt == LONG_PRESS_TIME ){
		  	  
                tx_event_flags_set(&key_event, KEY_PLASMA_LONG, TX_OR);
          	}
		
    }
	else if(plasma_cnt > 0 && KEY_PLASMA_VALUE() == KEY_UP){
		  if(plasma_cnt < LONG_PRESS_TIME){
		    tx_event_flags_set(&key_event, KEY_PLASMA_SHORT, TX_OR);

		  }
          plasma_cnt =0;

	}
	else if(KEY_WATER_VALUE() == KEY_DOWN && gpro_t.g_power_flag == true && gpro_t.g_ai_flag == false)
	{
	     water_cnt++;
		 
	}
	else if(KEY_WATER_VALUE() == KEY_UP && water_cnt >0 ){//OPEN OR CLOSE TEC
		
		 if(water_cnt < LONG_PRESS_TIME){
         	tx_event_flags_set(&key_event, KEY_WATER_SHORT, TX_OR); 
		 }
        water_cnt =0;
	}

#if DEBUG_ENABLE
	 debug_stack_key_check();
#endif 
    entry_key_counter++;
    tx_thread_sleep(2);//10ms*6=60 
	
    } 
}

 /**
 * @brief  :  static void vTaskStart(void *pvParameters
 * @note    
 * @param   None
 * @retval  None
 */
 static void key_event_thread_entry(ULONG thread_input)
{
   (void)thread_input;  /* 消除未使用的参数警告 */
    ULONG flags;
    UINT status;
	
	while(1)
    {
       status = tx_event_flags_get(&key_event,
                           			0xFFFFFFFF,
                           			TX_OR_CLEAR,
                           			&flags,
                           			TX_WAIT_FOREVER);//TX_NO_WAIT);//TX_WAIT_FOREVER);//
                           
     if(status == TX_SUCCESS){

	    if(flags & KEY_POWER_SHORT){

             key_power_short_handler();
		} 
<<<<<<< HEAD
		else if(flags & KEY_POWER_LONG  && gpro_t.fan_warning_flag ==false ){
			    
             key_power_long_handler();
		} 
	    else if(flags & KEY_AI_SHORT  && gpro_t.fan_warning_flag == false ){
             key_ai_short_handler();
		} 
		else if(flags & KEY_AI_LONG  && gpro_t.fan_warning_flag == false ){
             //key_mode_long_handler();
		} 
		else if(flags & KEY_FAN_SHORT  && gpro_t.fan_warning_flag == false ){
			 key_fan_short_handler();
		}
	    else if(flags & KEY_PLASMA_SHORT  && gpro_t.fan_warning_flag == false ){
             key_plasma_short_handler();
		}
		else if(flags & KEY_WATER_SHORT  && gpro_t.fan_warning_flag == false ){
			key_water_short_handler();
		}
=======
		else if(flags & KEY_POWER_LONG  && gpro_t.fan_warning_flag ==0 ){
			    
             key_power_long_handler();
		} 
	    else if(flags & KEY_AI_SHORT  && gpro_t.fan_warning_flag ==0 ){
             key_ai_short_handler();
		} 
		else if(flags & KEY_AI_LONG  && gpro_t.fan_warning_flag ==0 ){
             //key_mode_long_handler();
		} 
		else if(flags & KEY_FAN_SHORT  && gpro_t.fan_warning_flag ==0 ){
			 key_fan_short_handler();
		}
	    else if(flags & KEY_PLASMA_SHORT  && gpro_t.fan_warning_flag ==0){
             key_plasma_short_handler();
		}
>>>>>>> 9accb97395001de9c0844bb1d05a7c9ad6c06ca4
		
		#if DEBUG_ENABLE
			debug_stack_key_event_check();
		#endif 
     }
	
    }
      
 }
/********************************************************************************
	**
	*Function Name:
	*Function :
	*Input Ref: 
	*Return Ref:NO
	*
*******************************************************************************/
void wifi_semaphore_xtask(void)
{

  //tx_semaphore_put(&wifi_semaphore);
    // 投递到队列
   // tx_queue_send(&uart1_rx_queue, &data, TX_NO_WAIT);
     /* 中断中必须使用 TX_NO_WAIT，队列满则丢弃当前帧，绝不阻塞 */
   // tx_queue_send(&g_usart1_rx_queue, &rx_frame, TX_NO_WAIT);

}

#if DEBUG_ENABLE
static void debug_stack_ui_check(void)
{
    ULONG i;
   // ULONG unused = 0;
   ULONG temp_unused = 0; // 使用局部变量进行统计
    // 从数组起始位置（栈底/低地址）开始数连续的 0xEF
    for (i = 0; i < STACK_SIZE_UI; i++)
    {
        if (s_ui_stack[i] == 0xEF)
            temp_unused++;
        else
            break; 
    }
	unused_ui = temp_unused;  // 统计完后再赋值给全局变量，方便 Watch 窗口查看
    // 剩下的 unused 就是你安全的“护城河”
    // 如果 unused < 100 字节，你的 G030 就危险了！
}
static void debug_stack_key_check(void)
{
    ULONG i;
   // ULONG unused = 0;
   ULONG temp_unused = 0; // 使用局部变量进行统计


    // 从数组起始位置（栈底/低地址）开始数连续的 0xEF
    for (i = 0; i < STACK_SIZE_KEY; i++)
    {
        if (s_key_stack[i] == 0xEF)
            temp_unused++;
        else
            break; 
    }
    unused_key = temp_unused;  // 统计完后再赋值给全局变量，方便 Watch 窗口查看
    // 剩下的 unused 就是你安全的“护城河”
    // 如果 unused < 100 字节，你的 G030 就危险了！
}

static void debug_stack_decoder_check(void)
{
    ULONG i;
   // ULONG unused = 0;
   ULONG temp_unused = 0; // 使用局部变量进行统计


    // 从数组起始位置（栈底/低地址）开始数连续的 0xEF
    for (i = 0; i < STACK_SIZE_DECODER; i++)
    {
        if (s_decoder_stack[i] == 0xEF)
            temp_unused++;
        else
            break; 
    }
    unused_decoder = temp_unused;  // 统计完后再赋值给全局变量，方便 Watch 窗口查看
    // 剩下的 unused 就是你安全的“护城河”
    // 如果 unused < 100 字节，你的 G030 就危险了！
}

static void debug_stack_key_event_check(void)
{
    ULONG i;
   // ULONG unused = 0;
   ULONG temp_unused = 0; // 使用局部变量进行统计


    // 从数组起始位置（栈底/低地址）开始数连续的 0xEF
    for (i = 0; i < STACK_SIZE_EVENT; i++)
    {
        if (stack_event_pro[i] == 0xEF)
            temp_unused++;
        else
            break; 
    }
    unused_event = temp_unused;  // 统计完后再赋值给全局变量，方便 Watch 窗口查看
    // 剩下的 unused 就是你安全的“护城河”
    // 如果 unused < 100 字节，你的 G030 就危险了！
}


#endif 


