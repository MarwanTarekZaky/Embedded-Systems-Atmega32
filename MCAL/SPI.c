
#include "SPI.h"

void SPI_Init(MasterSlave_type mode)
{
	//master slave
	if (mode==MASTER)
	{
		SET_BIT(SPCR,MSTR);
	}
	else
	{
		CLR_BIT(SPCR,MSTR);
	}
	//clock	
	
	//enable
	SET_BIT(SPCR,SPE);
}


u8 SPI_SendReceive(u8 data)
{
	SPDR=data;
	
	while(!READ_BIT(SPSR,SPIF));
	
	return SPDR;
}

u8 SPI_SendReceive_runTimeOut(u8 data,u8*pdata_rec,u8 time)
{
	u8 c=0;
	SPDR=data;
	while(!READ_BIT(SPSR,SPIF)&&(c<10))
	{
		c++;
		_delay_ms(1);
	}
	if (c==10)
	{
		return 0;
	}
	pdata_rec=SPDR;
	return 1;
}
