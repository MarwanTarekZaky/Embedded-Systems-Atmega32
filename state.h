

#ifndef STATE_H_
#define STATE_H_

typedef enum{
	IDLE_S,
	LEFT_S,
	RIGHT_S,
	W8_S
	
	
	}state_type;
	
typedef enum{
	L_B,
	R_B,
	W_B
	}transitions_type;

void Idle(void);
void Left(void);
void Right(void);
void W8(void);
transitions_type Get_transition(void);



transitions_type T;
state_type current_state=IDLE_S;
state_type per_state=IDLE_S;

//L_B  R_B  W_B
void (*array[4][3])(void)={
	{Left,Right,W8},   //IDLE
	{Left,Idle, W8},   //LEFT
	{Idle,Right,W8},   //RIGHT
	{W8,  W8,   W8},   //w8
	
	
	
	while(1)
	{
		T=Get_transition();
		array[current_state][T]();
		
		switch(current_state)
		{
			case IDLE_S:
			switch(T)
			{
				case L_B:
				Left();
				current_state=LEFT_S;
				break;
				case R_B:
				Right();
				current_state=RIGHT_S;
				break;
				case W_B:
				W8();
				current_state=W8_S;
				per_state=IDLE_S;
				break;
			}
			case LEFT_S:
			switch(T)
			{
				case L_B:
				//Left();
				current_state=LEFT_S;
				break;
				case R_B:
				Idle();
				current_state=IDLE_S;
				break;
				case W_B:
				W8();
				current_state=W8_S;
				per_state=LEFT_S;
				break;
			}
			case RIGHT_S:
			switch(T)
			{
				case L_B:
				Idle();
				current_state=IDLE_S;
				break;
				case R_B:
				Right();
				current_state=RIGHT_S;
				break;
				case W_B:
				W8();
				current_state=W8_S;
				per_state=RIGHT_S;
				break;
			}
			case W8_S:
			switch(T)
			{
				case L_B:
				W8();
				current_state=W8_S;
				per_state=LEFT_S;
				break;
				case R_B:
				W8();
				current_state=W8_S;
				per_state=RIGHT_S;
				break;
				case W_B:
				if (per_state==IDLE_S)
				{
					Idle();
					current_state=IDLE_S;
				}
				else if (per_state==LEFT_S)
				{
					Left();
					current_state=LEFT_S;
				}
				break;
			}
			}*/
			
			
			
			

			}






#endif /* STATE_H_ */