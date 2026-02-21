
#include "Sensors.h"




u16 LM35_GetTemp(void)
{
	u16 temp;
	u16 volt=ADC_GetVolt(LM35_CH);
	temp=volt;
	
	return temp;
}


u8 POT_GetPerc(void)
{
	u16 adc=ADC_Read(POT_CH);
	u8 per=((u32)100*adc)/1023;
	return per;
	
}