

#include "UART_Services.h"

void UART_SendString(u8*str)
{
	u8 i;
	for (i=0;str[i];i++)
	{
		UART_Send(str[i]);
	}

}

void UART_ReceiveString(u8*str)
{
	u8 i=0;
	str[i]=UART_Receive();
	for (i=0;str[i]!=13;)
	{
		i++;
		str[i]=UART_Receive();
		
	}
	str[i]=0;
	
	
}


void UART_SendNumber(u32 num)
{
	UART_Send((u8)num);
	UART_Send((u8)(num>>8));
	UART_Send((u8)(num>>16));
	UART_Send((u8)(num>>24));
}
void UART_SendNumber2(u32 num)
{
	u8*p=&num;
	UART_Send(p[0]);
	UART_Send(p[1]);
	UART_Send(p[2]);
	UART_Send(p[3]);
}

u32 UART_ReceiveNumber(void)
{
	u32 num;
	u8 b0=UART_Receive();
	u8 b1=UART_Receive();
	u8 b2=UART_Receive();
	u8 b3=UART_Receive();
	num=(u32)b0|(u32)b1<<8|(u32)b2<<16|(u32)b3<<24;
	return num;
	
}
u32 UART_ReceiveNumber2(void)
{
	u32 num;
	u8*p=&num;
	p[0]=UART_Receive();
	p[1]=UART_Receive();
	p[2]=UART_Receive();
	p[3]=UART_Receive();
	
	return num;
	
}

void UART_SendStringCheckSum(u8*str)
{
	u8 i,len=0;
	u16 sum=0;
	for (len=0;str[len];len++);
	UART_Send(len);
	for (i=0;i<len;i++)
	{
		UART_Send(str[i]);
		sum=sum+str[i];
	}
	UART_Send((u8)sum);
	UART_Send((u8)(sum>>8));

}

u8 UART_ReceiveStringCheckSum(u8*str)
{
	u8 i,len,b0,b1;
	u16 sum_calc=0,sum_rec=0;
	len=UART_Receive();
	for (i=0;i<len;i++)
	{
		str[i]=UART_Receive();
		sum_calc+=str[i];
	}
	b0=UART_Receive();
	b1=UART_Receive();
	sum_rec=(u16)b0|(u16)b1<<8;
	str[i]=0;
	if (sum_rec==sum_calc)
	{
		return 1;
	}
	else
	{
		return 0;
	}

}


static u8*Tx_str[20];
static void FUNC_TX(void);
static void FUNC_RX(void);
static u8 j=0;
static u8*Rx_str;
void UART_SendStringAsynch(u8*str)
{
	
	//UART_Send(str[0]);
	Tx_str[j]=str;
	UART_TX_SetCallBack(FUNC_TX);
	UART_TX_InterruptEnable();
	j++;
}

static void FUNC_TX(void)
{
	static u8 i=1,k=0;
	if (Tx_str[k][i]!=0)
	{
		UART_SendNoBlock(Tx_str[k][i]);
		i++;
	}
	else
	{
		i=1;
		k++;
	}
}


void UART_ReceiveStringAsynch(u8*str)
{
	
UART_RX_SetCallBack(FUNC_RX);
	UART_RX_InterruptEnable();
	Rx_str=str;
	
}

static void FUNC_RX(void)
{
	static u8 i=0;
	Rx_str[i]=UART_ReceiveNoBlock();
	i++;
	
}

static u8 flag=0;



void UART_BCM_Runnabe(u8*str)
{
	static u8 i=0;
	
	if (flag==1)
	{
		if (str[i]!=0)
		{
			UART_SendNoBlock(str[i]);
			i++;
			flag=0;
		}
		
	}
}

static void FUNC_TX2(void)
{
	flag=1;
}