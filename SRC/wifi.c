
#include "stm32f401rbt6.h"
#include "gpio.h"
#include "systick.h"
#include "lcd.h"
#include "uart.h"
#include "wifi.h"
#include "adc.h"
 volatile unsigned char buffer_rx[1000];
 //extern volatile unsigned int x;
extern volatile unsigned int LM35_temp;
extern char arr[5];
extern char SSID[20];
extern char PASSWORD[20];
//volatile unsigned char buffer_rxx[1000];
///////////////////////////////////////////////////////////ADD CIPMUX
/**************************************************************************
*                  wifi_init(void)             
* Description : this function describes about the if wifi is not connected
if starts the initalization of wifi
* Arguments   : none                                                  
* Return Type : int                                                 
* Notes :  this function                                                      
****************************************************************************/
int wifi_init(void)
{
	char jap_buff[50];
	int ret;
	outstr_tx("AT+CWMODE=3\r\n");
	ret=WiFi_ok_response();
	if(ret==WIFINOTFOUND)
	{
		  KM_Lcd_Write_Cmd(0X01);
			KM_Lcd_Write_Str("AT+CWMODE FAIL");
			while(1);
	
	}
	  KM_Lcd_Write_Cmd(0X01);
		KM_Lcd_Write_Str("AT+CWMODE OK");
		sprintf(jap_buff,"AT+CWJAP=\"%s\",\"%s\"\r\n", SSID, PASSWORD);
	 outstr_tx(jap_buff);
	 KM_Mdelay_IT(15000);
	 // outstr_tx("AT+CWJAP=\"KMLearnX2-2.4G\",\"9963111084\"\r\n");
	 //outstr_tx("AT+CWJAP=\"VINAY\",\"1122334455\"\r\n");
	
	ret=WIFI_CWJAP_RESPONSE();
	
	if(ret== CONNECTIONFAIL )
	{
		  KM_Lcd_Write_Cmd(0X01);
			KM_Lcd_Write_Str("connection fail");
			KM_Lcd_Write_Cmd(0XC0);
			KM_Lcd_Write_Str("Reset the device");
			while(1);
	
	}
	if(ret==WRONGPASSWORD )
	{
		  KM_Lcd_Write_Cmd(0X01);
			KM_Lcd_Write_Str("wrong password");
			KM_Lcd_Write_Cmd(0XC0);
			KM_Lcd_Write_Str("check the password");
			while(1);
	}
	   
			
	if(ret==CONNECTED)
	{
		  KM_Lcd_Write_Cmd(0X01);
			KM_Lcd_Write_Str("WIFI CONNECTED");               //*****PROBLEM IF CONNECTION GOT IT IS GOING TO FAIL  CASE
			//KM_Lcd_Write_Cmd(0XC0);
			//KM_Lcd_Write_Str("Reset the device");
		
			KM_Lcd_Write_Cmd(0X01);
			KM_Lcd_Write_Str("AT+CWJAP OK");
			outstr_tx("AT+CIPMUX=0\r\n");
	
	}
			
			
	
			
return  WIFICONNECTED ; //0
}

/**************************************************************************
*                  WiFi_ok_response()             
* Description : function returns the wifi device found or not
* Arguments   : none                                                  
* Return Type : int                                                 
* Notes :  this function returns the  device gives the response of from the device or not 'ok' response                                                  
****************************************************************************/

int WiFi_ok_response(void)
{
	int i=0;
	char temp=0;

	while(1)
	{		
		//RETURN 0 RESPONSE NOT FOUND ,RETURN  VALUE RESPONSE FOUND INTO THE TEMP VARIABLE
		temp=uart6_time_out_inchar_rx ();               
		if(temp==0)
		{
			return WIFINOTFOUND;    //DATA NOT FOUND   
		}
		
		//STORES THE 1 BYTE DATA INTO BUFFER
		buffer_rx[i]=temp;
		
		//COMPARES THE CHARACTERS  'OK' FOUND OR NOT
		if(temp=='K')                                                   //ADDED CODE
		{
		if( (buffer_rx[i]=='K') && (buffer_rx[i-1]=='O') )
		{
			return WIFIFOUND;      //DATA FOUND 
		}
	 }
		i++;
	}
}

/**************************************************************************
*                  IS_WIFI_FOUND()             
* Description : function returns the wifi device found or not
* Arguments   : none                                                  
* Return Type : int                                                 
* Notes :  this function returns the   wifi device found or not based on the  
		WiFi_ok_response() function return value                                             
****************************************************************************/

int IS_WIFI_FOUND()
{	
	int ret=0;
	
	//TRANSFER THE DATA TO THE WIFI THROUGH UART
	outstr_tx("AT\r\n");
	
	//RETURN WIFIFOUND OR NOTFOUND TO RET VARAIBALE
	ret= WiFi_ok_response();  
	
	if(ret==WIFINOTFOUND)
	{
		return WIFINOTFOUND;
	}
	else
	{
		return WIFIFOUND;
	}
	
}

/*************************CHECK THE WIFI CONNECTED OR NOT****************/
int  WIFI_JAPQ_RESPONSE(void)
{
	 int i=0;
	 char temp=0;
	 while(1)
	{		
		temp=uart6_time_out_inchar_rx ();               
		if(temp == 0)
		{
			return -1;
		}
		buffer_rx[i]=temp;
		if((buffer_rx[i]=='o') && (buffer_rx[i-1]=='N'))
		{
			return  NOTCONNECTED;      //WIFI NOTCONNECTED
		}
		i++;
	}
	return CONNECTED;
	
	
}


//***********************WIFI CONNECTED STATUS*********************/
/**************************************************************************************************
*            WIFI_CWJAP_RESPONSE(void)     
* Description : this function describes about the wifi connected or not

* Arguments   : none                                                                         
* Return Type : int                                              
* Notes :  it checks the status of device wifi connected or not based on that it returns the value
****************************************************************************************************/

	int IS_WIFI_CONNECTED(void)
	{
    
		int ret;
		outstr_tx("AT+RST\r\n");
		KM_Mdelay_IT(8000);
		
		outstr_tx("AT+CWJAP?\r\n");
		//THIS FUNCTION RETURNS THE RESPONSE CONNECTED OR NOT CONNECTED
		ret=WIFI_JAPQ_RESPONSE();  
		
		if(ret==NOTCONNECTED)
	  {
			return NOTCONNECTED;    
		}
	 return CONNECTED;
	}
	
	/**************************************************************************
*            WIFI_CWJAP_RESPONSE(void)     
* Description : this function describes about the wifioperation

* Arguments   : none                                                                         
* Return Type : int                                              
* Notes :  
****************************************************************************/
		
int WIFI_CWJAP_RESPONSE(void)
{
	int i=0;
	char temp=0;

	while(1)
	{		
		temp=uart6_time_out_inchar_rx ();               //RETURN 0 RESPONSE NOT FOUND ,RETURN  AND VALUE RESPONSE FOUND
		if(temp==0)
		{
			return CONNECTIONFAIL;    //DATA NOT FOUND   
		}
		
		buffer_rx[i]=temp;
		
		//if( (buffer_rx[i]=='K') && (buffer_rx[i-1]=='O') )
		//{
		//	return WIFICONNECTED;      //0
		//}
		 if( ((buffer_rx[i]=='1') && (buffer_rx[i-1]==':'))||( (buffer_rx[i]=='4') && (buffer_rx[i-1]==':') ))
		{
			return  CONNECTIONFAIL   ;       // 1
		}
		else if( ((buffer_rx[i]=='2') && (buffer_rx[i-1]==':')) || ((buffer_rx[i]=='3') && (buffer_rx[i-1]==':')))
		{
			return WRONGPASSWORD ;     // 2
		}
		else if((buffer_rx[i]=='P') && (buffer_rx[i-1]=='I'))
		{
			return CONNECTED ;     // 2
		}

		i++;
	}
}


/**************************************************************************
*             WIFI_STATUS_RESPONSE(void)          
* Description : this function describes about the wifioperation

* Arguments   : none                                                                         
* Return Type : int                                              
* Notes : function  decribes the operation phase of wifi ,during operation phase connection lost,busy error,
wrong password it stops the opeartion phase ,it show the message the reset the device 
****************************************************************************/
int WIFI_STATUS_RESPONSE(void)
{
	
	int i=0;
	char temp=0;

	while(1)
	{		
		temp=uart6_time_out_inchar_rx ();               //RETURN 0 RESPONSE NOT FOUND ,RETURN  AND VALUE RESPONSE FOUND
		if(temp==0)
		{
			return -1;    //DATA NOT FOUND   
		}
		
		buffer_rx[i]=temp;
		

		 if(((buffer_rx[i]=='2') && (buffer_rx[i-1]==':')))
		{
			return    GOTIP ;      
		}
		 else if(((buffer_rx[i]=='3') && (buffer_rx[i-1]==':')))
		{
			return    STATUSCONNECTED ;       
		}
		else if(((buffer_rx[i]=='4') && (buffer_rx[i-1]==':')))
		{
			return   DISCONNECTED ;       
		}
		else if(((buffer_rx[i]=='5') && (buffer_rx[i-1]==':')))
		{
			return   CIPFAIL   ;  
		}
		

		i++;
	}
}
/**************************************************************************
*             WIFI_OPEARION(void)          
* Description : this function describes about the wifioperation

* Arguments   : none                                                                         //problem*****************
* Return Type : void                                                
* Notes : function  decribes the operation phase of wifi ,if wifi is discconected
it stops the operation ,we should reset the device
****************************************************************************/
int WIFI_OPEARION(void)
	{ 
		char buffer_string[100];
		char buffer_len[100];
		int ret,len=0,i=0;;
		outstr_tx("AT+CIPSTATUS\r\n");
		ret= WIFI_STATUS_RESPONSE();
		switch(ret)
		{
			case  GOTIP:	
				break;
			case  STATUSCONNECTED:    
				outstr_tx("AT+CIPCLOSE\r\n");
				KM_Mdelay_IT(1000);
			  break;
			case  DISCONNECTED :      
				break;
			
			case CIPFAIL       :      
				return DATANOTSEND;
				                        
						 								                        //problem**************
		}
		outstr_tx("AT+CIPSTART=\"TCP\",\"142.93.218.33\",80\r\n");
		KM_Mdelay_IT(500);
		sprintf(buffer_string,"GET /page.php?temp=%d&hum=30&dev=24\r\n",READ_ADC_TEMP());
		sprintf(buffer_len,"AT+CIPSEND=%d\r\n",my_str_len(buffer_string));
		outstr_tx(buffer_len);
		KM_Mdelay_IT(800);
		outstr_tx(buffer_string );                                               //************check
		KM_Mdelay_IT(800);
		return DATASEND	;
	}

	//this function return the len of string
	int my_str_len(char str[])
	{
		int i=0,len=0;
		while(str[i])
		{
			len++;
			i++;
		}
		return len;
	}