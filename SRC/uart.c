#include "stm32f401rbt6.h"
#include "gpio.h"
#include "systick.h"
#include "lcd.h"
#include "uart.h"

/**************************************************************************************************
*      outchar_tx(unsigned char c)       
* Description : this function describes the trasmit the data to external device

* Arguments   : unsigned char c                                                                         
* Return Type : void                                             
* Notes :  
****************************************************************************************************/
void outchar_tx(unsigned char c)
{
	while( !( USART6_SR & (0x01<<7)));        //CHECK THE TXE BIT STATUS ,SET BREAK
	
	USART6_DR=c;
}

/**************************************************************************************************
*     inchar_rx (void )     
* Description : this function describes the receive the data from  external device

* Arguments   :                                                                       
* Return Type : unsigned char                                           
* Notes :  
****************************************************************************************************/
unsigned char inchar_rx (void )
{
	while( !( USART6_SR & (0x01<<5))) ;        //RXNE BIT STATUS ,IF SET BREAK READ DATA
	
	
	 return (USART6_DR & 0XFF); 
}
/**************************************************************************************************
*     outstr_tx(char str[]) 
* Description : this function describes the trasmit the external to external device

* Arguments   :  char str[]                                                                     
* Return Type :                                          
* Notes :  
****************************************************************************************************/

void outstr_tx(char str[])
{
	int i=0;
	while(str[i]!='\0')
	{
		outchar_tx(str[i]);           
		i++;
	}
}
/**************************************************************************************************
*           uart6_init(void)
* Description : this function describes the initalization of uart

* Arguments   :  void                                                                 
* Return Type :  void                                    
* Notes :  
****************************************************************************************************/
void uart6_init(void)
{
	RCC_AHB1ENR |=0X4;                 //ENABLE CLOCK FOR GPIOA
	
	GPIOC_MODER &=~(0X3<<12);
	GPIOC_MODER &=~(0X3<<14);
	GPIOC_MODER |=(0x0A)<<12;           // CONFIGURE THE 6 7 PINS AS ALTERNATE FUNCTION
	
	GPIOC_AFRL	|=(0x8<<24);           //TRANSMIT FUNCTION CONFIGURE
	GPIOC_AFRL	|=(0x8<<28);           //RECIEVE  FUNCTION CONFIGURE
	
	RCC_APB2ENR |=(0X01<<5);         //ENABLE THE CLOCK FOR UART6
}

/**************************************************************************************************
*           uart6_config(void)
* Description : this function describes the configuration of uart

* Arguments   :  void                                                                 
* Return Type :  void                                    
* Notes :  
****************************************************************************************************/

void uart6_config(void)
{
	
			//SET THE BAUD RATE IN BRR
			USART6_BRR |=(0x8B);          //BAURD RATE FOR WIFI
	
			//SET RE IN CR1
			USART6_CR1 |=(0X1<<2);
				
			//SET TE IN CR1
			USART6_CR1 |=(0X1<<3);
				
		
			//SET UE 13th BIT IN CR1 TO ENABLE THE UART 
			USART6_CR1 |=(0X1<<13); 


}

unsigned char uart6_time_out_inchar_rx (void )
{
	int i=0;
 
	while(i<1000000)
	{
		if(USART6_SR & (0x01<<5))
		{
			return  (USART6_DR & (0xFF));
		}
		i++;

	}
	return 0;
}



//CHECK THE GPIOMODER REGISTER 