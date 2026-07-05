#include <stdio.h>
/**********************************************************************
*                     PERIPHERAL ADDRESSES                            
***********************************************************************/
/**************************BASE ADDRESSES START************************/
#define RCC_BASEADDRESS 			       0x40023800
#define GPIOA_BASEADDRESS  		       0x40020000
#define GPIOB_BASEADDRESS  		       0x40020400
#define GPIOC_BASEADDRESS  		       0x40020800               
#define SYSCFG_BASEADDRESS  	     	0x40013800
#define EXTI_BASEADDRESS 		        0x40013C00 
#define NVIC_ISER_BASEADDRESS 	    0xE000E100
#define USART6_BASEADDRESS 		      0x40011400 
#define  ADC_BASEADDRESSES 	        0x40012000
/**************************BASE ADDRESSES END----------------------------*/

/***************************PHYSICAL ADDRESS CLOCK***************************/
#define  	RCC_AHB1ENR 		*(volatile int *)(RCC_BASEADDRESS +0x30)  
#define 	RCC_APB2ENR 		*(volatile int *)(RCC_BASEADDRESS +0x44)	
#define 	RCC_APB1ENR 		*(volatile int *)(RCC_BASEADDRESS +0x40)	

/**************************************clock ----------------------------*/
/***************************PHYSICAL ADDRESS GPIOA ***************************/
#define  	GPIOA_MODER		*(volatile int *)(GPIOA_BASEADDRESS +0X00)  
#define  	GPIOA_PUPDR		*(volatile int *)(GPIOA_BASEADDRESS +0X0C) 	
#define  	GPIOA_IDR 	  *(volatile int *)(GPIOA_BASEADDRESS +0X10)
#define  	GPIOA_ODR	    *(volatile int *)(GPIOA_BASEADDRESS +0X14) 
#define  	GPIOA_AFRL  *(volatile int *)(GPIOA_BASEADDRESS +0X20) 
	
/***************************PHYSICAL ADDRESS GPIOB***************************/	


#define  	GPIOB_MODER		*(volatile int *)(GPIOB_BASEADDRESS +0X00) 
#define  	GPIOB_PUPDR		*(volatile int *)(GPIOB_BASEADDRESS +0X0C)	
#define  	GPIOB_IDR 	  *(volatile int *)(GPIOB_BASEADDRESS +0X10) 
#define  	GPIOB_ODR	    *(volatile int *)(GPIOB_BASEADDRESS +0X14) 
	
/***************************PHYSICAL ADDRESS GPIOC***************************/	


#define  	GPIOC_MODER		*(volatile int *)(GPIOC_BASEADDRESS +0X00) 
#define  	GPIOC_PUPDR		*(volatile int *)(GPIOC_BASEADDRESS +0X0C) 	
#define  	GPIOC_IDR 	  *(volatile int *)(GPIOC_BASEADDRESS +0X10) 
#define  	GPIOC_ODR	    *(volatile int *)(GPIOC_BASEADDRESS +0X14) 
#define  	GPIOC_AFRL  *(volatile int *)(GPIOC_BASEADDRESS +0X20) 
	
/***************************PHYSICAL ADDRESS SYSCFG***************************/
#define  	SYSCFG_EXTICR1   *(volatile int *)(SYSCFG_BASEADDRESS  +0X08) 	
#define  	SYSCFG_EXTICR2   *(volatile int *)(SYSCFG_BASEADDRESS  +0X0C) 
#define  	SYSCFG_EXTICR3   *(volatile int *)(SYSCFG_BASEADDRESS  +0X10) 		
#define  	SYSCFG_EXTICR4   *(volatile int *)(SYSCFG_BASEADDRESS  +0X14)
	
/***************************PHYSICAL ADDRESS EXTI***************************/
#define  	EXTI_IMR  			*(volatile int *)(EXTI_BASEADDRESS +0X00) 	
#define  	EXTI_FTSR   			*(volatile int *)(EXTI_BASEADDRESS +0X0C) 
#define  	EXTI_RTSR   			*(volatile int *)(EXTI_BASEADDRESS +0X08) 	
#define  	EXTI_PR  			*(volatile int *)(EXTI_BASEADDRESS +0X14)

/***************************PHYSICAL ADDRESS NVIC ***************************/

#define  	 NVIC_ISER0 			*(volatile int *)(NVIC_ISER_BASEADDRESS +0X00)
#define  	 NVIC_ISER1			*(volatile int *)(NVIC_ISER_BASEADDRESS +0X04)
#define  	 NVIC_ISER2			*(volatile int *)(NVIC_ISER_BASEADDRESS +0X08)
	

/****************************END PHYSICAL ADDRESS PERIPHERAL---------------*/

#define  	STK_CTRL 		*(volatile int *)	(0xE000E010 )
#define   STK_LOAD		*(volatile int *)	(0xE000E014 )
#define   STK_VAL			*(volatile int *)	(0xE000E018 )

/****************************UART6 PHYSICAL ADDRESS ************************/
#define  	USART6_SR	    *(volatile int *)(USART6_BASEADDRESS +0X00)  
#define  	USART6_DR	    *(volatile int *)(USART6_BASEADDRESS +0X04)  
#define  	USART6_BRR	  *(volatile int *)(USART6_BASEADDRESS +0X08)  
#define  	USART6_CR1	  *(volatile int *)(USART6_BASEADDRESS +0X0C)
	
/*****************************************************************************/


/***********************************ADC PHYSICAL ADDRESSES****************/
#define  	 ADC_SR			        *(volatile int *)( ADC_BASEADDRESSES+0X00)
#define  	 ADC_CR1		        *(volatile int *)( ADC_BASEADDRESSES+0X04)
#define  	 ADC_CR2		        *(volatile int *)( ADC_BASEADDRESSES+0X08)
#define  	 ADC_ADC_HTR	     	*(volatile int *)( ADC_BASEADDRESSES+0X24)
#define  	 ADC_ADC_LTR	     	*(volatile int *)( ADC_BASEADDRESSES+0X28)	
#define  	 ADC_SQR1		      	*(volatile int *)( ADC_BASEADDRESSES+0X2C)
#define  	 ADC_SQR2           *(volatile int *)( ADC_BASEADDRESSES+0X30)
#define  	 ADC_SQR3		       	*(volatile int *)( ADC_BASEADDRESSES+0X34)
#define  	 ADC_DR 		        *(volatile int *)( ADC_BASEADDRESSES+0X4C)

/**********************************ADC END****************************/

