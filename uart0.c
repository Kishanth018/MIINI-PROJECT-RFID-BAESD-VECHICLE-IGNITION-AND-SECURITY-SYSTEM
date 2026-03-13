#include<lpc21xx.h>
#include"lcd,string_header.h"
#define LED1 1<<10
#define LED2 1<<11
#define MOTOR 1<<12
#define BUZZER 1<<13
#define IN1 1<<17      //motor rotation control
#define IN2 1<<18      //motor rotation control

//FUNCTION DECLARATION
void UART1_INIT(void);
void UART1_TXstring(unsigned char*str);
char UART1_RX(void);

unsigned char authorized_id[13]="0F0184A3B92C"; //VARIABLE DECLARATION
unsigned char received_id[13];


int main()
{
	int i,j,match;
	PINSEL0|=1<<16|1<<18;                         //P0.8 and P0.9 UART CONFIGURATION
	IODIR0|=LED1|LED2|MOTOR|BUZZER|IN1|IN2;    //OUTPUT PINS
	
	//LCD OPERATION
	LCD_INIT();
	LCD_CMD(0x80);
	LCD_STR("RFID VECHICLE  ");
	LCD_CMD(0xc0);
	LCD_STR("IGNITION SYSTEM");
  delay_millisecond(1200);
	LCD_CMD(0x80);
	LCD_STR("SCAN RFID TAG TO");
	LCD_CMD(0xc0);
	LCD_STR("UNLOCK VECHICLE ");
	
	//UART OPERATION
	UART1_INIT();             //UART INITIALIZATION
	while(1)
	{
		match=1;
		UART1_TXstring("scan the RFID tag\r\n");       //terminal command
		delay_millisecond(200);
		
	//TAG ID REGOCNITION
		for(i=0;i<12;i++)
		{
			received_id[i]=UART1_RX();
		}
		received_id[i]='\0';
		
		
	//PRINT THE RECEIVED UID
		UART1_TXstring(received_id);  
		UART1_TXstring("\r\n");
		
	//CHECKING VALID UID	
		for(j=0;j<12;j++)
		{
			if(authorized_id[j]!=received_id[j])
			{
				match=0;
				break;
			}
		}
		
		if(match)                      //valid conditon
		{
			IOSET0|=MOTOR;                //motor ON
			IOSET0|=LED1;                 //LED ON
			IOSET0|=IN1;                  //Motor forward rotation write 1
			IOCLR0|=IN2;                  //Motor forward rotation write 0
 			
			//LCD COMMAND
			LCD_CMD(0x01);
			LCD_CMD(0x80);
			LCD_STR("ACCESS GRANTED  ");
			LCD_CMD(0xC0);
			LCD_STR("ENGINE ON       ");
			UART1_TXstring("ACCESS GRANTED\r\n");               //terminal command4
			IOCLR0|=LED2;                 							 //(RED)LED OFF
			IOCLR0|=BUZZER;               							 //BUZZER OFF
		}
		
		else                            //invalid condition
		{
			IOSET0|=LED2;                  //(RED)LED2 ON
			IOSET0|=BUZZER;                //ALARM ON
			IOCLR0|=MOTOR;                //motor OFF
			IOCLR0|=LED1;                 //LED 1 OFF
			LCD_CMD(0x01);
			LCD_CMD(0x80);
			LCD_STR("INVALID TAG     ");
			LCD_CMD(0xC0);
			LCD_STR("ACCESS DENIED   ");
			UART1_TXstring("ACCESS DENIED INVALID TAG\r\n");     //terminal command
		}
	}
}
//UART0 CONFIGURATION
void UART1_INIT(void)
{
	U1LCR=0x83;
	U1DLL=97;
	U1DLM=0;
	U1LCR=0x03;
}

// UART1 RECEIVE
char UART1_RX(void)
{
	{
		while(((U1LSR>>0)&1)==0);
		return U1RBR;
	}
}
//UART1 TRANSMIT
void UART1_TXstring(unsigned char*str)
{
	while(*str)
	{
		while(((U1LSR>>5)&1)==0);
		U1THR=*str++;
	}
}


