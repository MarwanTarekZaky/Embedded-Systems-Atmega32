
#define  F_CPU  8000000UL
#include <util/delay.h>
#include "MemMap.h"
#include "StdTypes.h"
#include "Utils.h"
#include "DIO_Interface.h"
#include "LCD.h"
#include "KeyPad.h"
#include "ADC.h"
#include "Timers.h"
#include "Sensors.h"
#include "EX_Interrupt.h"
static volatile u8 flag=0,c=0;
static volatile u16 t1,t2;
#include "Timers_Services.h"
#include "UART.h"
#include "SPI.h"	
#include "WDT.h"
#include <avr/eeprom.h>

static volatile u8 data[20];	
	
void RX_Func(void)
{
	static u8 i=0;
	data[i]=UART_ReceiveNoBlock();
	i++;
	flag++;
}






int main(void)
{
	sei();
	u8 x,n=0,i=0,str[20],str2[20];
	DIO_Init();
	LCD_Init();
	ADC_Init(ADC_VCC,ADC_SCALER_64);

LCD_WriteString("WDT");
_delay_ms(500);
LCD_WriteString("  TEST");
	u8 data_send='a',data_rece;
	while(1)
	{

		LCD_GoTo(0,10);
		LCD_WriteNumber(n);
		n++;
		if(n==5)
		{
			WDT_Set(timeout_130ms,timeout_65ms);
			SPI_SendReceive();
		    WDT_Stop();
		}
		if (n==10)
		{
			n=0;
		}
		
		_delay_ms(300);
	}
	
	
}

