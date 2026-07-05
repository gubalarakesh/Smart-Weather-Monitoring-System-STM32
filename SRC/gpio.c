#include "gpio.h" 
#include "stm32f401rbt6.h"
/**************************************************************************
*                  KM_GPIO_Init(int )              
* Description : Function to initalize the clock for peripherals                                             
* Arguments   : int                                                   
* Return Type : none                                                  
* Notes :  enable the clock                                                      
****************************************************************************/
void  KM_GPIO_Init(int port)
{
	switch(port)
	{
		case GPIOB: RCC_AHB1ENR |=(0X01<<port);
							break;
		case GPIOC: RCC_AHB1ENR |=(0X01<<port);
						break;
		case ADC:  RCC_APB2ENR  |=(0X01<<port);
						break;
		case SYSCFG:  RCC_APB2ENR  |=(0X01<<port);
						break;
		
	}
}



/**************************************************************************
*                  KM_GPIO_Pin_Mode(int,int,int )              
* Description : Function to configure the pins as INPUT MODE OR OUTPUT MODE based on arguments                                          
* Arguments   : port,pin,mode                                                  
* Return Type : none                                                  
* Notes :  configure the particular ports pin to INPUT OR OUTPUT MODE                                                    
****************************************************************************/

void KM_GPIO_Pin_Mode(int port, int pin, int mode)
{
	if(port==GPIOB)
	{
		if(mode==OUT)
		{ 
			GPIOB_MODER	&=~(0x3<<(pin*2));
			GPIOB_MODER	|=(0x01<<(pin*2));
		}
		else if(mode==IN)
		{
			GPIOB_MODER	&=~(0x3<<(pin*2));
			GPIOB_MODER	|=(0x00<<(pin*2));
		}
		
		else if(mode==ANALOG)
		{
			GPIOB_MODER	&=~(0x3<<(pin*2));
			GPIOB_MODER	|=(0x3<<(pin*2));
		}
		
		
	}
	else if (port ==GPIOC)
	{
		if(mode==OUT)
		{ 
			GPIOB_MODER	&=~(0x3<<(pin*2));
			GPIOB_MODER	|=(0x1<<(pin*2));
		}
		else if(mode==IN)
		{
			GPIOB_MODER	&=~(0x3<<(pin*2));
		}
		else if(mode==ANALOG)
		{
			GPIOC_MODER	&=~(0x3<<(pin*2));
			GPIOC_MODER	|=(0x3<<(pin*2));
		}
		
	}
}



/**************************************************************************
*                 KM_GPIO_Write_Pin(int,int,int )              
* Description : Function to write the data to output (GPIOX_ODR REGISTER  )                                     
* Arguments   : port,pin,data(SET/RESET)                                                
* Return Type : none                                                  
* Notes :  write the data paricular pin to output                                                 
****************************************************************************/
void KM_GPIO_Write_Pin(int port, int pin, int data)
	
{
		if(port==GPIOA)
			{
				if(data==RESET)
				{ 
					GPIOA_ODR &=~(0x01<<pin);
				}
				else if(data==SET)
				{
					GPIOA_ODR |=(0x01<<pin);
				}
			}

		else if(port==GPIOB)
			{
				if(data==RESET)
				{ 
					GPIOB_ODR &=~(0x01<<pin);
				}
				else if(data==SET)
				{
					GPIOB_ODR |=(0x01<<pin);
				}
			}
			else if(port==GPIOC)
			{
				if(data==RESET)
				{ 
					GPIOC_ODR &=~(0x01<<pin);
				}
				else if(data==SET)
				{
					GPIOC_ODR |=(0x01<<pin);
				}
			}
			
	
}


/**************************************************************************
*                 KM_GPIO_Read_Pin(int,int)              
* Description : Function to write the read the input data (GPIOX_IDR REGISTER  )                                     
* Arguments   : port,pin                                              
* Return Type : none                                                  
* Notes :  read the data from particular bit without disturbing other bits                                               
****************************************************************************/
int KM_GPIO_Read_Pin(int port, int pin)
{
	if(port==GPIOA)
	{
		return (GPIOA_IDR & (0X01<< pin));
	}
	else if(port==GPIOB)
	{
		return (GPIOB_IDR & (0X01<< pin));
	}
	else if(port==GPIOC)
	{
		return (GPIOC_IDR & (0X01<< pin));
	}
	return 0;
}

/**************************************************************************
*                 KM_GPIO_Toggle(int,int,int )              
* Description : Function to write the data to output (GPIOX_ODR REGISTER  ) toggle the bit                                    
* Arguments   : port,pin   (SET/RESET)                                                
* Return Type : none                                                  
* Notes :  write the data paricular pin to output                                                 
****************************************************************************/
void KM_GPIO_Toggle(int port, int pin)
{
	switch(port)
	{
		case GPIOA:
			break;
		case GPIOB: GPIOB_ODR ^=(0x01<<pin);
		break;
		
	}
}

/**************************************************************************
*             KM_GPIO_PUPDR,int(int,int)              
* Description :                                  
* Arguments   : port,pin ,pupdr                                             
* Return Type : none                                                  
* Notes :                                        
****************************************************************************/
//void KM_GPIO_PUPDR(int port,int pin,int pupdr  )
//void KM_GPIO_PUPDR(GPIOA,10,01)
void KM_GPIO_PUPDR(int port,int pin,int pupdr  )
{
	switch(port)
	{
		
		case GPIOA: 
								
							switch (pupdr) 
				
							{		  
				
									case PU : GPIOA_PUPDR &=~(0x3<<(pin*2));
														GPIOA_PUPDR |=(0x01<<(pin*2));
														break;
									case PD : GPIOA_PUPDR &=~(0x3<<(pin*2));
														GPIOA_PUPDR |=(0x2<<(pin*2));
														break;
				
							}
							
							
							
		case GPIOB: 
							switch (pupdr) 
				
							{		  
				
									case PU : GPIOB_PUPDR &=~(0x3<<(pin*2));
														GPIOB_PUPDR |=(0x01<<(pin*2));
														break;
									case PD : GPIOB_PUPDR &=~(0x3<<(pin*2));
														GPIOB_PUPDR |=(0x2<<(pin*2));
														break;
				
							}
		case GPIOC: 
								
							switch (pupdr) 
				
							{		  
				
									case PU : GPIOC_PUPDR &=~(0x3<<(pin*2));
														GPIOC_PUPDR |=(0x01<<(pin*2));
														break;
									case PD : GPIOC_PUPDR &=~(0x3<<(pin*2));
														GPIOC_PUPDR |=(0x2<<(pin*2));
														break;
				
							}
		
									default: break;
	}
}

//pass the arguments IMR,FTSR,RTSR,PIN
//EX:IMR=1,FTSR=1,RTSE=1,PIN=10
void EXTI_config(int imr,int ftsr,int rtsr,int pin)
{
	if(imr==1)
	{
		EXTI_IMR |=(0x01<<pin);
	}
	if(ftsr==1)
	{
		EXTI_FTSR |=(0x01<<pin);
	}
	if(rtsr==1)
	{
		EXTI_RTSR |=(0x01<<pin);
	}
}
//configure the pin as interruptvoid 
//SYSCFG_INTERRUPT_CONFIG(int port,int pin)
//SYSCFG_INTERRUPT_CONFIG(GPIOA,10)
void SYSCFG_INTERRUPT_CONFIG(int port,int pin)
{
	switch(port)
	{
		case GPIOA:if((pin>=0)&& (pin<=3))
									{
										SYSCFG_EXTICR1 |=(0x0<<((pin-0)*4));
									}
									else if(pin>=4 && (pin<=7))
									{
										SYSCFG_EXTICR2 |=(0x0<<((pin-4)*4));
									}
									else if(pin>=8 && (pin<=11))
									{
										SYSCFG_EXTICR3 |=(0x0<<((pin-8)*4));
									}
									else if(pin>=12 && (pin<=15))
									{
										SYSCFG_EXTICR3 |=(0x0<<((pin-12)*4));
									}
	
	
		case  GPIOB:   if((pin>=0)&& (pin<=3))
										{
											SYSCFG_EXTICR1 |=(0x1<<((pin-0)*4));
										}
										else if(pin>=4 && (pin<=7))
										{
											SYSCFG_EXTICR2 |=(0x1<<((pin-4)*4));
										}
										else if(pin>=8 && (pin<=11))
										{
											SYSCFG_EXTICR3 |=(0x1<<((pin-8)*4));
										}
										else if(pin>=12 && (pin<=15))
										{
											SYSCFG_EXTICR3 |=(0x1<<((pin-12)*4));
										}

	
	
	
		case GPIOC : if((pin>=0)&& (pin<=3))
									{
										SYSCFG_EXTICR1 |=(0x2<<((pin-0)*4));
									}
									else if(pin>=4 && (pin<=7))
									{
										SYSCFG_EXTICR2 |=(0x2<<((pin-4)*4));
									}
									else if(pin>=8 && (pin<=11))
									{
										SYSCFG_EXTICR3 |=(0x2<<((pin-8)*4));
									}
									else if(pin>=12 && (pin<=15))
									{
										SYSCFG_EXTICR3 |=(0x2<<((pin-12)*4));
									}
       }
}
//CLEAR THE PENDING REGISTER
void IMR_PR_CLEAR(int pin)
{
	 EXTI_PR |=(0x01<<pin);
}