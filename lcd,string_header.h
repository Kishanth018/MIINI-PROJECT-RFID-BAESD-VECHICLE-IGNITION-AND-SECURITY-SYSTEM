#include<lpc21xx.h>
#include"delay.h"
#define LCD_D 0xff
#define RS 1<<15
#define E 1<<16

//FUNCTION DECLARATION
void LCD_INIT(void);
void LCD_CMD(unsigned char cmd);
void LCD_DATA(unsigned char ch);
void LCD_STR(unsigned char*str);

void LCD_INIT(void)
{
	IODIR0|=LCD_D|RS|E;
	LCD_CMD(0x01);
	LCD_CMD(0x02);
	LCD_CMD(0x0c);
	LCD_CMD(0x38);
}
void LCD_CMD(unsigned char cmd)
{
	IOCLR0=LCD_D;
	IOSET0=cmd;
	IOCLR0=RS;
	IOSET0=E;
	delay_millisecond(2);
	IOCLR0=E;
}
void LCD_DATA(unsigned char ch)
{
	IOCLR0=LCD_D;
	IOSET0=ch;
	IOSET0=RS;
	IOSET0=E;
	delay_millisecond(2);
	IOCLR0=E;
}
void LCD_STR(unsigned char*str)
{
	while(*str)
	{
		LCD_DATA(*str++);
	}
}


