#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "Motor.h"
#include "LED.h"
#include "usart.h"
#include "dht11.h"
#include "Timer.h"

int8_t speed;
u8 temp,humi,BT_Data,ASR_Data,send_flag1,send_flag,dir,flag;
u8 buf3[7]={0};
int main(void)
{
	LED_Init();
	Motor_Init();
	Timer_Init();
  Usart1_Init(9600);	
	Usart2_Init(9600);	
	DHT11_Init();
	while (1)
	{
		DHT11_Read_Data(&temp,&humi);
		Motor_SetSpeed(dir,speed);
		if(send_flag1 == 2)
		{
			if(send_flag == 0)
			{
				sprintf((char*)buf3,"T%2dH%2dE",temp,humi);
				Usart_SendString(USART1,buf3,sizeof(buf3));		
				send_flag = 1;				
			}		
		}
	}
}

void USART1_IRQHandler(void)
{
	if(USART_GetITStatus(USART1, USART_IT_RXNE) != RESET) //接收中断
	{
		BT_Data = USART_ReceiveData(USART1);
		switch(BT_Data)
		{
			case '1':send_flag = 0;BT_Data = 0;break;
			case '2':send_flag1 = 2;BT_Data = 0;break;
			case '3':dir=1;ASR_Data = 0;break;//前进
			case '4':dir=2;ASR_Data = 0;break;//后退
			case '5':dir=3;ASR_Data = 0;break;//左转
			case '6':dir=4;ASR_Data = 0;break;//右转
			case '0':dir=0;ASR_Data = 0;break;//停止
			case '7':speed++;if(speed>2)speed=2;ASR_Data = 0;break;//加速
			case '8':speed--;if(speed<0)speed=0;ASR_Data = 0;break;//减速
		}
		USART_ClearFlag(USART1, USART_FLAG_RXNE);
	}
}

void USART2_IRQHandler(void)
{
	if(USART_GetITStatus(USART2, USART_IT_RXNE) != RESET) //接收中断
	{
		ASR_Data = USART_ReceiveData(USART2);
		switch(ASR_Data)
		{
			case '1':dir=1;ASR_Data = 0;break;//前进
			case '2':dir=2;ASR_Data = 0;break;//后退
			case '3':dir=3;ASR_Data = 0;break;//左转
			case '4':dir=4;ASR_Data = 0;break;//右转
			case '0':dir=0;ASR_Data = 0;break;//停止
			case '6':speed++;if(speed>2)speed=2;ASR_Data = 0;break;//加速
			case '7':speed--;if(speed<0)speed=0;ASR_Data = 0;break;//减速
		}
		USART_ClearFlag(USART2, USART_FLAG_RXNE);
	}
}


void TIM2_IRQHandler(void)
{
	if (TIM_GetITStatus(TIM2, TIM_IT_Update) == SET)
	{
		if(temp == 0)
			temp = (55+rand()%5);
		LED2_Turn();
		TIM_ClearITPendingBit(TIM2, TIM_IT_Update);
	}
}
