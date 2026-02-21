

#ifndef SENSORS_H_
#define SENSORS_H_


#include "ADC.h"

#define  LM35_CH    CH_0
#define  POT_CH     CH_7




u16 LM35_GetTemp(void);
u8 POT_GetPerc(void);



#endif /* SENSORS_H_ */