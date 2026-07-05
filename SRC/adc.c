#include "stm32f401rbt6.h"
#include "gpio.h"
#include "systick.h"
#include "lcd.h"
#include "ADC.h"
//extern volatile unsigned int x;    
volatile unsigned int x;    
//extern volatile unsigned int temp;
extern volatile unsigned int LM35_temp;

/**************************************************************************************************
*           KM_ADC_Init(void)   
* Description : this function describes about initalization of ADC

* Arguments   : none                                                                         
* Return Type : void                                             
* Notes :  
****************************************************************************************************/
void KM_ADC_Init(void)
{
	KM_GPIO_Init(GPIOC);
	KM_GPIO_Pin_Mode(GPIOC, P0_ADC10,ANALOG);
	KM_GPIO_Pin_Mode(GPIOC, P1_ADC11,ANALOG);
	KM_GPIO_Init(ADC);
	
		//ENABLE THE SCAN MODE
		//ADC_CR1 |=(0X01<<8) ; 	
	
		//SET THE LENGTH OF SEQUENCE 		
		//ADC_SQR1 |=(0X01<<20 );                               
	
		//ADC_IN11   SET WITH 'A' IN FIRST FIVE BITS
		ADC_SQR3 |=0xA;   

	  //ADC_IN11   SET WITH 'B' IN FIRST FIVE BITS	
		//ADC_SQR3 |=(0xB<<5);                                 
	
	
		//SET THE ADC AS INTERRUPT IN 18TH BIT '1'
		NVIC_ISER0 |=(0X1<<18);
	

		//ENABLE EOCIE 		BIT INTERRUPT	 
			ADC_CR1 |=0x01<<5;  
			
		//SET THE EOCS BIT '1'
		ADC_CR2 |=(0X01 <<10);
			
		//SET THE 0-TH BIT WITH '1' ADON  BIT
		ADC_CR2  |=0x01;                                       
}

void KM_ADC_Read(void)
{
		//SET THE 'SWSTART' IN ADC_CR2 REGISTER IN 30TH-BIT WITH '1'
		ADC_CR2  |=(0x01<<30);                      
}
/**************************************************************************************************
*          READ_ADC_TEMP() 

* Description : this function describes ,it reads the temp from LM35 sensor and returns the value
* Arguments   : none                                                                         
* Return Type : void                                             
* Notes :  this function describes ,it reads the temp from LM35 sensor and returns the value and print on lcd
****************************************************************************************************/

//It reads the temperature from adc return temp value create global(LM35_temp)  
 int READ_ADC_TEMP()
 {
	   
	  	KM_ADC_Read();
	    KM_Mdelay_IT(200);
	     return (LM35_temp*(0.08));                   //declare the global varibale in main function
 }
	