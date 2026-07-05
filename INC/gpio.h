/**************************** PINS  ***********************/

#define UP_SW    8
#define DN_SW    9
#define EN_SW    10
#define BUZZER   12
#define RED      13
#define GREEN		 14

//PORT
#define GPIOA     0
#define GPIOB     1
#define GPIOC    	2
#define ADC       8
#define SYSCFG    14
//INPUT OUTPUT MODE
#define IN       0
#define OUT      1
#define ANALOG   0x3
//SET RESET 
#define RESET    0
#define SET      1

//PULL UP PULL DOWN
#define PU 				1
#define PD        0
//ADC PIN CHANNEL 
#define P0_ADC10   0
#define P1_ADC11   1

/**************************** PINS END ***********************/

/**************************************************************************
*                  KM_GPIO_Init(int )              
* Description : Function to initalize the clock for peripherals                                             
* Arguments   : int                                                   
* Return Type : none                                                  
* Notes :  enable the clock                                                      
****************************************************************************/
void KM_GPIO_Init(int port);


/**************************************************************************
*                  KM_GPIO_Pin_Mode(int,int,int )              
* Description : Function to configure the pins as INPUT MODE OR OUTPUT MODE based on arguments                                          
* Arguments   : port,pin,mode                                                  
* Return Type : none                                                  
* Notes :  configure the particular ports pin to INPUT OR OUTPUT MODE                                                    
****************************************************************************/

void KM_GPIO_Pin_Mode(int port, int pin, int mode);

/**************************************************************************
*                 KM_GPIO_Write_Pin(int,int,int )              
* Description : Function to write the data to output (GPIOX_ODR REGISTER  )                                     
* Arguments   : port,pin,data(SET/RESET)                                                
* Return Type : none                                                  
* Notes :  write the data paricular pin to output                                                 
****************************************************************************/
void KM_GPIO_Write_Pin(int port, int pin, int data);

/**************************************************************************
*                 KM_GPIO_Toggle(int,int,int )              
* Description : Function to write the data to output (GPIOX_ODR REGISTER  ) toggle the bit                                    
* Arguments   : port,pin   (SET/RESET)                                                
* Return Type : none                                                  
* Notes :  write the data paricular pin to output                                                 
****************************************************************************/
void KM_GPIO_Toggle(int port, int pin);


/**************************************************************************
*                 KM_GPIO_Read_Pin(int,int)              
* Description : Function to write the read the input data (GPIOX_IDR REGISTER  )                                     
* Arguments   : port,pin                                              
* Return Type : none                                                  
* Notes :  read the data from particular bit without disturbing other bits                                               
****************************************************************************/
int KM_GPIO_Read_Pin(int port, int pin);



/**************************************************************************
*             KM_GPIO_PUPDR,int(int,int)              
* Description :                                  
* Arguments   : port,pin ,pupdr                                             
* Return Type : none                                                  
* Notes :                                        
****************************************************************************/
void KM_GPIO_PUPDR(int port,int pin,int pupdr );


//EX:IMR=1,FTSR=1,RTSE=1,PIN=10
void EXTI_config(int imr,int ftsr,int rtsr,int pin);


//configure the pin as interruptvoid 
//SYSCFG_INTERRUPT_CONFIG(int port,int pin)
//SYSCFG_INTERRUPT_CONFIG(GPIOA,10)
void SYSCFG_INTERRUPT_CONFIG(int port,int pin);


//CLEAR THE PENDING REGISTER
//void IMR_PR_CLEAR(int pin);
//void IMR_PR_CLEAR(10);
void IMR_PR_CLEAR(int pin);

