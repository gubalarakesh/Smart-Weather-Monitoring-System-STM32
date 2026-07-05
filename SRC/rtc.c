
#include "stm32f401rbt6.h"
#include "gpio.h"
#include "systick.h"
#include "lcd.h"
#include "uart.h"
#include "wifi.h"
#include "adc.h"
#include "i2c.h"
#include "rtc.h"
extern int ret;
extern char found[10];
extern unsigned char rtc_data[8];
extern unsigned char T_date[];
extern volatile unsigned int LM35_temp;
//={0x00,0x39,0x14,0x04,0x026,0x02,0x26};
extern volatile unsigned int EN_F;
//function prints the time and Date on Lcd

/************************/

extern int   buffer[128];
extern char  found[10];

extern volatile unsigned int INTERUPTEN;

extern unsigned char EPROM_DATA[10];



//to change the date and time
extern unsigned char buff_Tdate[];
extern volatile unsigned int sec;
extern volatile unsigned int min;
extern volatile unsigned int hrs;
extern volatile unsigned int dt;
extern volatile unsigned int m;
extern volatile unsigned int y;

extern char seconds[];
extern char minutes[];
extern char hours[];
extern char date[];
extern char month[];
extern char year[];
extern	int COUNT[];
extern	volatile unsigned int EN_F;
extern	volatile unsigned int UP_SW_F;
extern	volatile unsigned int DW_SW_F;
//extern	volatile unsigned int LM35_F=0;
extern	volatile unsigned int INIT_F;

void Task1_ReadRTC_WriteLCD_1Sec(void)
{
	if(EN_F==1)
						{
							RTC_READ();
							EN_F=0;
						}
						RTC_WRITE();
						sprintf(found,"%02x:%02x:%02x",rtc_data[2]&0x1f,rtc_data[1]&0x7f,rtc_data[0]&0x7f);
					  KM_Lcd_Write_Cmd(0x80);
						KM_Lcd_Write_Str(found);
						KM_Lcd_Write_Cmd(0xc0);
						sprintf(found,"%02x:%02x:%2x",rtc_data[4]&0x3f,rtc_data[5]&0x1f,rtc_data[6]&0xff);
						KM_Lcd_Write_Str(found);
}


//function reads the PRINT THE TEMPERATURE VALUE
void Task2_ReadLM35_WriteLCD_5Sec(void)
{
      KM_Lcd_Write_Cmd(0X89);
			KM_Lcd_Write_Str("T:");		
			KM_lcd_i_a_str((LM35_temp)*0.08);
		  KM_Lcd_Write_Cmd(0X8d);
			KM_Lcd_Write_Data(0xDF);
		  KM_Lcd_Write_Data('C');
}

void  RTC_WRITE(void)
{
	//example   ret = KM_I2C_Mem_Read( 0x68, 0x00, 0x01, rtc_data, 7); 
   KM_I2C_Mem_Read(0X68,0X00,0X01,rtc_data, 7);
	
}
void  RTC_READ(void)
{
    //ret = KM_I2C_Mem_Write(0x68, 0x00, 0x01, T_Date, 7);
	    KM_I2C_Mem_Write(0x68,0x00,0x01,T_date,7);
	
}
//function push the temp to server every five seconds
void Task3_Wi_Fi_Tx(void)
{
	ret=WIFI_OPEARION();
			if(ret!=0)
			{
				 KM_Lcd_Write_Cmd(0xca);
				 KM_Lcd_Write_Str("error");
			}
			
			else
			{
    			KM_Lcd_Write_Cmd(0xca);
//				KM_Lcd_Write_Cmd(0x01);
				 KM_Lcd_Write_Str("   ");
				KM_Lcd_Write_Cmd(0xcd);
				 KM_Lcd_Write_Str("ok");
			}
}

//configure switchs as interrupt 
void SWITCH_INTERRUPT(void)
{
	//KM_GPIO_PUPDR(int port,int pin,int pupdr );
				KM_GPIO_PUPDR(2,8,01);
				KM_GPIO_PUPDR(2,9,01);
				KM_GPIO_PUPDR(2,10,01);
				
				//SYSCFG_INTERRUPT_CONFIG(int port,int pin)
        //SYSCFG_INTERRUPT_CONFIG(GPIOA,10)
        SYSCFG_INTERRUPT_CONFIG(2,8);
				SYSCFG_INTERRUPT_CONFIG(2,9);
				SYSCFG_INTERRUPT_CONFIG(2,10);
	      
				
				//EX:IMR=1,FTSR=1,RTSE=1,PIN=10
              EXTI_config(1,1,0,8);
				EXTI_config(1,1,0,9);
				EXTI_config(1,1,0,10);
				NVIC_ISER1 |=0X01<<8;	
				NVIC_ISER0 |=0X01<<23;	
}
void I2C_scan(void)
{	
	int j=0,i=0;
	for(i=0;i<=127;i++)
	{
		ret=KM_I2C_IsDeviceReady(i<<1,2000);
		if(ret==1)
		{
			buffer[j]=i;
			j++;
		}
	}
	
}


void seconds_config(void)
 {
	 if(UP_SW_F==1 && EN_F==1)
			   {
				
            KM_Lcd_Write_Cmd(0x80);	
						sec++;
						if(sec>59)
						{
							sec=0;
						}
				    buff_Tdate[0]=sec;
				    sprintf(seconds,"%02d",buff_Tdate[0]);
					  KM_Lcd_Write_Str(seconds);
						UP_SW_F=0;
			    }
				 if(DW_SW_F==1 && EN_F==1)
			   {
				
            KM_Lcd_Write_Cmd(0x80);	
					  sec--;
						if(sec==0 || sec==-1)
						{
							sec=59;
						}
					
						
				    buff_Tdate[0]=sec;
				    sprintf(seconds,"%02d",buff_Tdate[0]);
					  KM_Lcd_Write_Str(seconds);
						DW_SW_F=0;
			    } 
 }
 void minutes_config(void)
 {
	 if(UP_SW_F==1 && EN_F==2)
			   {
				
            KM_Lcd_Write_Cmd(0x83);	
						min++;
						if(min>59)
						{
							min=0;
						}
				    buff_Tdate[1]=min;
				    sprintf(minutes,"%02d",buff_Tdate[1]);
					  KM_Lcd_Write_Str(minutes);
						UP_SW_F=0;
			    }
				 if(DW_SW_F==1 && EN_F==2)
			   {
				
            KM_Lcd_Write_Cmd(0x83);	
					  min--;
						if(min==0 || min==-1)
						{
							min=59;
						}
					
						
				    buff_Tdate[1]=min;
				    sprintf(minutes,"%02d",buff_Tdate[1]);
					  KM_Lcd_Write_Str(minutes);
						DW_SW_F=0;
			    }
 }
 void hours_config(void)
 {
	 					 if(UP_SW_F==1 && EN_F==3)
			   {
				
            KM_Lcd_Write_Cmd(0x86);	
						hrs++;
						if(hrs>24)
						{
							hrs=0;
						}
				    buff_Tdate[2]=hrs;
				    sprintf(hours,"%02d",buff_Tdate[2]);
					  KM_Lcd_Write_Str(hours);
						UP_SW_F=0;
			    }
				 if(DW_SW_F==1 && EN_F==3)
			   {
				
            KM_Lcd_Write_Cmd(0x86);	
					  hrs--;
						if(hrs==0 || hrs==-1)
						{
							hrs=23;
						}
					
						
				    buff_Tdate[2]=hrs;
				    sprintf(hours,"%02d",buff_Tdate[2]);
					  KM_Lcd_Write_Str(hours);
						DW_SW_F=0;
			    }
 }
 void date_config(void)
 {
	  if(UP_SW_F==1 && EN_F==4)
			   {
				
            KM_Lcd_Write_Cmd(0xc0);	
						dt++;
						if(dt>=32)
						{
							dt=1;
						}
				    buff_Tdate[3]=dt;
				    sprintf(date,"%02d",buff_Tdate[3]);
					  KM_Lcd_Write_Str(date);
						UP_SW_F=0;
			    }
				 if(DW_SW_F==1 && EN_F==4)
			   {
				
            KM_Lcd_Write_Cmd(0xc0);	
					  dt--;
						if(dt==0 || dt==-1)
						{
							dt=31;
						}
					
						
				    buff_Tdate[3]=dt;
				    sprintf(date,"%02d",buff_Tdate[3]);
					  KM_Lcd_Write_Str(date);
						DW_SW_F=0;
			    }
				 
 }
 
 void month_config(void)
 {
	  if(UP_SW_F==1 && EN_F==5)
			   {
				
            KM_Lcd_Write_Cmd(0xc3);	
						m++;
						if(m>12)
						{
							m=1;
						}
				    buff_Tdate[4]=m;
				    sprintf(month,"%02d",buff_Tdate[4]);
					  KM_Lcd_Write_Str(month);
						UP_SW_F=0;
			    }
				 if(DW_SW_F==1 && EN_F==5)
			   {
				
            KM_Lcd_Write_Cmd(0xc3);	
					  m--;
						if(m==0 || m==-1)
						{
							m=12;
						}
					
						
				    buff_Tdate[4]=dt;
				    sprintf(month,"%02d",buff_Tdate[4]);
					  KM_Lcd_Write_Str(month);
						DW_SW_F=0;
			    }
				 
 }
 void year_config(void)
 {
	  if(UP_SW_F==1 && EN_F==6)
			   {
				
            KM_Lcd_Write_Cmd(0xc6);	
						y++;
						if(y>99)
						{
							y=20;
						}
				    buff_Tdate[5]=y;
				    sprintf(year,"%02d",buff_Tdate[5]);
					  KM_Lcd_Write_Str(year);
						UP_SW_F=0;
			    }
				 if(DW_SW_F==1 && EN_F==6)
			   {
				
            KM_Lcd_Write_Cmd(0xc6);	
					  y--;
						if( y==19)
						{
							y=99;
						}
					
						
				    buff_Tdate[5]=y;
				    sprintf(year,"%02d",buff_Tdate[5]);
					  KM_Lcd_Write_Str(year);
						DW_SW_F=0;
			    }
				 
 }
 void update_date(void)
 {
	 if(EN_F==7)
	 {
      //unsigned char T_date[]={0x00,0x39,0x14,0x04,0x026,0x02,0x26};
			//unsigned char buff_Tdate[]={0,0,0,0,0,0,0};
		// sprintf(found,"%02x:%02x:%02x",rtc_data[2]&0x1f,rtc_data[1]&0x7f,rtc_data[0]&0x7f);
		 //sprintf(found,"%02x:%02x:%2x",rtc_data[4]&0x3f,rtc_data[5]&0x1f,rtc_data[6]&0xff);
		 //T_date[]={0x00,0x39,0x14,0x04,0x026,0x02,0x26};
		 T_date[0]=  dec_to_bcd(buff_Tdate[0]);
		 T_date[1]=  dec_to_bcd(buff_Tdate[1]);
		 T_date[2]=  dec_to_bcd(buff_Tdate[2]);
		 T_date[4]=  dec_to_bcd(buff_Tdate[3]);
		 T_date[5]=  dec_to_bcd(buff_Tdate[4]);
		 T_date[6]=  dec_to_bcd(buff_Tdate[5]);
		 RTC_READ();
		 EN_F=0;
		 INIT_F=0;
		 INTERUPTEN=0;
		 
	 }
 }
 unsigned char dec_to_bcd(unsigned char val)
 {
	 return ((val/10)<<4) |(val%10);
 }
 void EEPROMREAD(void)
 {
	 //KM_I2C_Mem_Write(0x68, 0x00, 0x01, T_Date, 7);
	 KM_I2C_Mem_Write(0x50,0x00,0x01,EPROM_DATA,3);
 }