
#ifndef SPI_H_
#define SPI_H_

#include "StdTypes.h"
#include "MemMap.h"
#include "Utils.h"


typedef enum{
	MASTER,
	SLAVE
	}MasterSlave_type;

void SPI_Init(MasterSlave_type mode);

u8 SPI_SendReceive(u8 data);




#endif /* SPI_H_ */