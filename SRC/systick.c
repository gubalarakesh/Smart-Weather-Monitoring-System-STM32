#include "systick.h"
#include "stm32f401rbt6.h"

volatile unsigned int temp_count,count;

/**************************************************************************
*             KM_Systick_Init(void)              
* Description : initalize the systick time clock source,interrupt,enable the timer                                 
* Arguments   : none                                          
* Return Type : none                                                  
* Notes :                                        
****************************************************************************/

void KM_Systick_Init(void)
{
	STK_LOAD=16000;
	STK_VAL=0X01;
	STK_CTRL |=(0X7);
}


/**************************************************************************
*             KM_Mdelay_IT(int n)             
* Description : function generates the 'n' millisec delay it is hardware delay                                 
* Arguments   : int n                                         
* Return Type : none                                                  
* Notes :    function generates the 'n' millisec delay it is hardware delay 
					
****************************************************************************/
void KM_Mdelay_IT(int n)
	 {
			temp_count=count+n;
			STK_LOAD=(16000-1);
			STK_VAL=0X01;
		 while(temp_count>count);
			
	 }
	 void KM_udelay_IT(int n)
	 {
			temp_count=count+n;
			STK_LOAD=(16-1);
			STK_VAL=0X01;
		 while(temp_count>count);
			
	 }
	 
	void KM_Mdelay(int n)
	{
			
		while(n)
		{
		  STK_LOAD=16000;
			STK_VAL=0X01;
		  while(!(STK_CTRL & (0x01<<16)));
			n--;
		}
	}
	void KM_udelay(int n)
	{
			while(n)
			{
			STK_LOAD=16;
			STK_VAL=0X01;
		 while(!(STK_CTRL & (0x01<<16)))
			n--;
			}
	}
	
	void KM_Delay_ms(int n)
	{
			temp_count=count+n;
			STK_LOAD=(16000-1);
			STK_VAL=0X01;
		 while(temp_count>count);
	}
	 void SysTick_Handler(void)
	 {
		 count++;
	 }
	 
	 
	 
	 