

#include "MemMap.h"
#include "Utils.h"


/***************************  PIN CONFIG******************************/
#define  SEGMENT_PORT    PORTD
/*********************************************************************/




unsigned char  SegNumbers[]={ 0x3F, 0x06, 0x5B, 0x4F, 0x66, 0x6D, 0x7D, 0x07, 0x7F, 0x6F };

void segment_display(unsigned char n)
{
	PORTC=SegNumbers[n/10];
	PORTD=SegNumbers[n%10];
}

void segment_display_BCD(unsigned char n)
{
	int x=n%10;
	int y=n/10;
	SEGMENT_PORT=y|x<<4;
	
}
void segment_display_MUX(unsigned char n)
{
	int x=n%10;
	int y=n/10;
	SET_BIT(PORTD,1);
	CLR_BIT(PORTD,0);
	
	SEGMENT_PORT=SegNumbers[y];
	_delay_ms(1);
	SET_BIT(PORTD,0);
	CLR_BIT(PORTD,1);
	
	SEGMENT_PORT=SegNumbers[x];
	_delay_ms(1);
	
}