

#ifndef KEYPAD_H_
#define KEYPAD_H_

#include "DIO_Interface.h"



/*********************************Config***************************/

#define  FIRST_OUTPUT  PINB0
#define  FIRST_INPUT   PIND0

#define  ROWS     4  
#define  COLS     4
#define  NO_KEY  'N'

static u8 KeysArray[ROWS][COLS]={{'7','8','9','a'},
						         {'4','5','6','b'},
						         {'1','2','3','e'},
						         {'c','0','=','f'}
						        };
							  
/*********************************************************************/							  

u8 KEYPAD_GetKey(void);
	
	
							  

#endif /* KEYPAD_H_ */