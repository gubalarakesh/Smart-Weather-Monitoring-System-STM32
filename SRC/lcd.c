#include "lcd.h"
#include "stm32f401rbt6.h"
#include "systick.h"
#include "gpio.h"

//KM_Lcd_Pin_Init(LCD_PORT, LCD_D4, LCD_D5, LCD_D6, LCD_D7, LCD_RS, LCD_RW, LCD_EN);

extern char arr[5];
void KM_Lcd_Pin_Init(int port, int p0 , int p1 , int p2 , int p3, int p4, int p5, int p8)
{
	
	
	switch (port)
	{
	
		case GPIOB :  KM_GPIO_Pin_Mode(port, p0, OUT);
									KM_GPIO_Pin_Mode(port, p1, OUT);
			 						KM_GPIO_Pin_Mode(port, p2, OUT);
									KM_GPIO_Pin_Mode(port, p3, OUT);
									KM_GPIO_Pin_Mode(port, p4, OUT);
									KM_GPIO_Pin_Mode(port, p5, OUT);
									KM_GPIO_Pin_Mode(port, p8, OUT);
									break;
		
		case GPIOC :  KM_GPIO_Pin_Mode(port, p0, OUT);
									KM_GPIO_Pin_Mode(port, p1, OUT);
									KM_GPIO_Pin_Mode(port, p2, OUT);
									KM_GPIO_Pin_Mode(port, p3, OUT);
									KM_GPIO_Pin_Mode(port, p4, OUT);
									KM_GPIO_Pin_Mode(port, p5, OUT);
									KM_GPIO_Pin_Mode(port, p8, OUT);
									break;
		
								
	}

}
void KM_Lcd_Init(void)
{
	KM_Mdelay_IT(20);
	KM_Lcd_Write_Cmd(0x33);
	KM_Mdelay_IT(6);
	KM_Lcd_Write_Cmd(0x32);
	
	KM_Lcd_Write_Cmd(0x0c);

	KM_Lcd_Write_Cmd(0x01);
	
	KM_Lcd_Write_Cmd(0x80);
}

void write_high_nibble(unsigned char data  )
{
		//GPIOB_ODR &=~(0X0F);
		data =data>>4;
		KM_GPIO_Write_Pin(GPIOB ,LCD_D4,RESET);
		KM_GPIO_Write_Pin(GPIOB ,LCD_D4,(data & 0x01));
		KM_GPIO_Write_Pin(GPIOB ,LCD_D5,RESET);
		KM_GPIO_Write_Pin(GPIOB ,LCD_D5,(data>>1)& 0x01);
		KM_GPIO_Write_Pin(GPIOB ,LCD_D6,RESET);
		KM_GPIO_Write_Pin(GPIOB ,LCD_D6,(data>>2)& 0x01);
		KM_GPIO_Write_Pin(GPIOB ,LCD_D7,RESET);
		KM_GPIO_Write_Pin(GPIOB ,LCD_D7, (data>>3)& 0x01);
		//GPIOB_ODR |= (data & 0XF0 ) >>4;
		KM_GPIO_Write_Pin(GPIOB ,LCD_EN,SET);
		KM_Mdelay_IT(20);
		KM_GPIO_Write_Pin(GPIOB ,LCD_EN,RESET);
		
}
void write_low_nibble(unsigned char data )
{
		//KM_GPIO_Write_Pin(GPIOB ,LCD_EN,RESET);
		//GPIOB_ODR &=~(0X0F);
		
		KM_GPIO_Write_Pin(GPIOB ,LCD_D4,RESET);
		KM_GPIO_Write_Pin(GPIOB ,LCD_D4,(data & 0x01));
		KM_GPIO_Write_Pin(GPIOB ,LCD_D5,RESET);
		KM_GPIO_Write_Pin(GPIOB ,LCD_D5,(data>>1)& 0x01);
		KM_GPIO_Write_Pin(GPIOB ,LCD_D6,RESET);
		KM_GPIO_Write_Pin(GPIOB ,LCD_D6,(data>>2)& 0x01);
		KM_GPIO_Write_Pin(GPIOB ,LCD_D7,RESET);
		KM_GPIO_Write_Pin(GPIOB ,LCD_D7,(data>>3)& 0x01); 
		//GPIOB_ODR |= (data & 0x0F);
		KM_GPIO_Write_Pin(GPIOB ,LCD_EN,SET);
		KM_Mdelay_IT(20);
		KM_GPIO_Write_Pin(GPIOB ,LCD_EN,RESET);
		
}
void KM_Lcd_Write_Data(unsigned char data)
{
		KM_GPIO_Write_Pin(GPIOB ,LCD_RS,SET);
		write_high_nibble(data);
		write_low_nibble(data);
}
void KM_Lcd_Write_Cmd(unsigned char data)
{
		KM_GPIO_Write_Pin(GPIOB ,LCD_RS,RESET);
		write_high_nibble(data);
		write_low_nibble(data);
}


//void KM_Lcd_Write_Str(volatile unsigned char str[])
void KM_Lcd_Write_Str(char str[])
{
	int i=0;
	for(i=0;str[i];i++) 
	{
		KM_Lcd_Write_Data(str[i]);
		if(i==15)
		{
			KM_Lcd_Write_Cmd(0xc0);
		}
	}
}
void  KM_lcd_i_a(int n)
{
	//volatile unsigned char arr[5];
	volatile unsigned int i=0;
	volatile unsigned int a=n;
	
	while(n)
	{
		n/=10;
		i++;
	}
	arr[i]='\0';
	i--;
	while(a)
	{
		arr[i]=(a%10)+'0';
		a/=10;
		i--;
	}
	
 }
//it will integer to str ( i to a)
void  KM_lcd_i_a_str(int n)
{
	//volatile unsigned char arr[5];
	volatile unsigned int i=0;
	volatile unsigned int a=n;
	char arr[50];
	if(n==0)
	{
		i=1;
		arr[i--]='\0';
		arr[i]='0';
	}
	
	if(n>0)
	{
	while(n)
	{
		n/=10;
		i++;
	}
	arr[i]='\0';
	i--;
	while(a)
	{
		arr[i]=(a%10)+'0';
		a/=10;
		i--;
	}
 }
	 KM_Lcd_Write_Str(arr);
 }