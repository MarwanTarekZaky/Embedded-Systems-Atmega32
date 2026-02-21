
#include "ADC.h"



void ADC_Init(ADC_Vref_type vref,ADC_Scaler_type scaler)
{
	//vref
	switch(vref)
	{
		case ADC_AREF:
		CLR_BIT(ADMUX,REFS1);
		CLR_BIT(ADMUX,REFS0);
		break;
		case ADC_VCC:
		CLR_BIT(ADMUX,REFS1);
		SET_BIT(ADMUX,REFS0);
		break;
		case ADC_V256:
		SET_BIT(ADMUX,REFS1);
		SET_BIT(ADMUX,REFS0);
		break;	
	}
	// prescaler (clock) 
	ADCSRA=ADCSRA&0xf8;//11111000
	scaler=scaler&0x07;//00000111
	ADCSRA=ADCSRA|scaler;
	//adjust read to the right
	CLR_BIT(ADMUX,ADLAR);
	// adc enable
	SET_BIT(ADCSRA,ADEN);
}

u16 ADC_Read(ADC_Channel_type ch)
{
	// select channel
	ADMUX&=0xe0;//0b11100000
	ADMUX|=ch;

	//start conversion
	SET_BIT(ADCSRA,ADSC);
	//w8 until conversion end
	while(READ_BIT(ADCSRA,ADSC));// busy wait
	
	// READING
	return ADC;
}

static u8 read_flag=1;

void ADC_StartConversion(ADC_Channel_type ch)
{
	if (read_flag==1)
	{
		// select channel
		ADMUX&=0xe0;//0b11100000
		ADMUX|=ch;

		//start conversion
		SET_BIT(ADCSRA,ADSC);
		read_flag=0;
	}
	
}
u16 ADC_GetRead(void)
{
	while(READ_BIT(ADCSRA,ADSC));// busy wait
	read_flag=1;
	// READING
	return ADC;
}


u16 ADC_GetReadNoBlock(void)
{
	return ADC;
}

u8 ADC_GetReadPeriodicCheck(u16*pdata)
{
	if(READ_BIT(ADCSRA,ADSC)==0)
	{
		*pdata=ADC;
		read_flag=1;
		return 1;
	}
	else
	{
		return 0;
	}
}



u16 ADC_GetVolt(ADC_Channel_type ch)
{
	u16 adc=ADC_Read(ch);
	
	u16 volt=((u32)adc*5000)/1024;
	return volt;
}
