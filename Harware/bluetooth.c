#include "stm32f10x.h"                  // Device header
#include <stdio.h>
#include <stdarg.h>
#include "BlueTooth.h" 
#include "HeadName.h" 

//uint8_t USART_RxPacket[4];//HEX数据包
//uint8_t USART_TxPacket[4];
//char USART_RxPacket[100];
//uint8_t USART_RxFlag;
void BlueTooth_Init()
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_USART1,ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);//语音
	
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_USART3,ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB,ENABLE);//蓝牙
	//蓝牙
	GPIO_InitTypeDef GPIO_Initstructure;
	GPIO_Initstructure.GPIO_Mode=GPIO_Mode_AF_PP;
	GPIO_Initstructure.GPIO_Pin=GPIO_Pin_10;//USART3的TX
	GPIO_Initstructure.GPIO_Speed=GPIO_Speed_50MHz;
	GPIO_Init(GPIOB,&GPIO_Initstructure);
	GPIO_Initstructure.GPIO_Mode=GPIO_Mode_IPU;
	GPIO_Initstructure.GPIO_Pin=GPIO_Pin_11;//USART3的RX
	GPIO_Initstructure.GPIO_Speed=GPIO_Speed_50MHz;
	GPIO_Init(GPIOB,&GPIO_Initstructure);
	//语音模块
	GPIO_Initstructure.GPIO_Mode=GPIO_Mode_AF_PP;
	GPIO_Initstructure.GPIO_Pin=GPIO_Pin_9;//USART1的TX
	GPIO_Initstructure.GPIO_Speed=GPIO_Speed_50MHz;
	GPIO_Init(GPIOA,&GPIO_Initstructure);
	GPIO_Initstructure.GPIO_Mode=GPIO_Mode_IPU;
	GPIO_Initstructure.GPIO_Pin=GPIO_Pin_10;//USART1的RX
	GPIO_Initstructure.GPIO_Speed=GPIO_Speed_50MHz;
	GPIO_Init(GPIOA,&GPIO_Initstructure);
	//蓝牙
	USART_InitTypeDef USART_Initstructure;
	USART_Initstructure.USART_BaudRate=9600;
	USART_Initstructure.USART_HardwareFlowControl=USART_HardwareFlowControl_None;//不需要硬件流控制
	USART_Initstructure.USART_Mode=USART_Mode_Rx|USART_Mode_Tx;//接受和发送
	USART_Initstructure.USART_Parity=USART_Parity_No;//不需要校验位
	USART_Initstructure.USART_StopBits=USART_StopBits_1;//停止位为1
	USART_Initstructure.USART_WordLength=USART_WordLength_8b;//字节为8
	USART_Init(USART3,&USART_Initstructure);
	//语音模块
	USART_Initstructure.USART_BaudRate=9600;
	USART_Initstructure.USART_HardwareFlowControl=USART_HardwareFlowControl_None;//不需要硬件流控制
	USART_Initstructure.USART_Mode=USART_Mode_Rx|USART_Mode_Tx;//接受和发送
	USART_Initstructure.USART_Parity=USART_Parity_No;//不需要校验位
	USART_Initstructure.USART_StopBits=USART_StopBits_1;//停止位为1
	USART_Initstructure.USART_WordLength=USART_WordLength_8b;//字节为8
	USART_Init(USART1,&USART_Initstructure);
	
	
	USART_ITConfig(USART1,USART_IT_RXNE,ENABLE);//打开USART1的中断 语音
	USART_ITConfig(USART3,USART_IT_RXNE,ENABLE);//打开USART3的中断 蓝牙
	//蓝牙
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
	NVIC_InitTypeDef NVIC_Initstructure;
	NVIC_Initstructure.NVIC_IRQChannel=USART3_IRQn;
	NVIC_Initstructure.NVIC_IRQChannelCmd=ENABLE;
	NVIC_Initstructure.NVIC_IRQChannelPreemptionPriority=1;
	NVIC_Initstructure.NVIC_IRQChannelSubPriority=1;
	NVIC_Init(&NVIC_Initstructure);
	//语音
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
	NVIC_Initstructure.NVIC_IRQChannel=USART1_IRQn;
	NVIC_Initstructure.NVIC_IRQChannelCmd=ENABLE;
	NVIC_Initstructure.NVIC_IRQChannelPreemptionPriority=1;
	NVIC_Initstructure.NVIC_IRQChannelSubPriority=1;
	NVIC_Init(&NVIC_Initstructure);
	
	USART_Cmd(USART3,ENABLE);//USART3使能
	USART_Cmd(USART1,ENABLE);//USART1使能
}



//void USART_SedByte(uint8_t Byte)
//{
//	USART_SendData(USART3,Byte);
//	while(USART_GetFlagStatus(USART3,USART_FLAG_TXE)==RESET);
//}

//void USART_SedArry(uint8_t *Arry,uint8_t Length)
//{
//	for(uint8_t i=0;i<Length; i++)
//	{
//		USART_SedByte(Arry[i]);
//	}
//}
//void USART_SedString(char *String)
//{
//	for(uint8_t i=0;String[i]!='\0'; i++)
//	{
//		USART_SedByte(String[i]);
//	}
//}

//uint16_t POW(uint32_t X, uint32_t Y)
//{
//	uint32_t Result;
//	for(uint8_t i=0;i<Y;i++)
//	{
//		Result = Result * X;
//	}
//	return Result;
//}
//void BlueTooth_SedNum(uint16_t Num, uint16_t Length)
//{
//	for(uint8_t i = 0;i<Length;i++)
//	{
//		USART_SendData(USART3,Num/POW(10,(Length -i -1))%10);
//	}
//}
//uint8_t USART_GetFlag(void)
//{
//	
//	if(USART_GetFlagStatus(USART3,USART_FLAG_RXNE)==SET)
//	{
//		USART_RxFlag=0;
//		return 1;
//	}
//	return 0;
//}
//int fputc(int ch, FILE *f)
//{
//	USART_SedByte(ch);
//	return ch;
//}

//void USART_Printf(char *format, ...)
//{
//	char String[100];
//	va_list arg;
//	va_start(arg, format);
//	vsprintf(String, format, arg);
//	va_end(arg);
//	USART_SedString(String);
//}

//void USART_SendPacket(void)
//{
//	USART_SedByte(0xFF);
//	USART_SedArry(USART_TxPacket, 4);
//	USART_SedByte(0xFE);
//}
//void USART3_IRQHandler(void)//接收hex数据包
//{
//	static uint8_t RxState =0;
//	static uint8_t PrxState = 0;
//	if(USART_GetFlagStatus(USART3,USART_FLAG_RXNE)==SET)
//	{
//		uint8_t RxData = USART_ReceiveData(USART3);
//		if(RxState==0)
//		{
//			if(RxData == 0XFF)
//			{
//				RxState =1;
//				PrxState=0;
//			}
//		}
//		else if(RxState==1)
//		{
//			USART_RxPacket[PrxState] = RxData;
//			PrxState++;
//			if(PrxState >=4)
//			{
//				RxState=2;
//			}
//		}
//		else if(RxState==2)
//		{			
//			if(RxData==0xFE)
//			{
//				RxState=0;
//				USART_RxFlag=1;
//			}
//		}
//	USART_ClearFlag(USART3,USART_FLAG_RXNE);
//	}
//}

//void USART3_IRQHandler(void)//接收hex数据包
//{
//	static uint8_t RxState =0;
//	static uint8_t PrxState = 0;
//	if(USART_GetFlagStatus(USART3,USART_FLAG_RXNE)==SET)
//	{
//		uint8_t RxData = USART_ReceiveData(USART3);
//		if(RxState==0)
//		{
//			if(RxData == '@')
//			{
//				RxState =1;
//				PrxState=0;
//			}
//		}
//		else if(RxState==1)
//		{
//			if(RxData == '\r')
//			{
//				RxState=2;
//			}
//			else 
//			{
//				USART_RxPacket[PrxState] = RxData;
//				PrxState++;
//			}

//		}
//		else if(RxState==2)
//		{			
//			if(RxData=='\n')
//			{
//				RxState=0;
//				USART_RxPacket[PrxState] ='\0';
//				USART_RxFlag=1;
//			}
//		}
//	USART_ClearFlag(USART3,USART_FLAG_RXNE);
//	}
//}
void USART1_IRQHandler(void)//语音
{
	if(USART_GetITStatus(USART1,USART_IT_RXNE)==SET)//如果接受到
	{
		
		if(USART_ReceiveData(USART1)==0x29)//放松的趴下
		{
			Face_Mode=0;
			Action_Mode=0;
		}
		else if(USART_ReceiveData(USART1)==0x30)//蹲下
		{
			Face_Mode=1;
			Action_Mode=1;
		}
		else if(USART_ReceiveData(USART1)==0x31)//直立
		{
			Face_Mode=5;
			Action_Mode=2;

		}
		else if(USART_ReceiveData(USART1)==0x32)//趴下
		{
			Face_Mode=1;
			Action_Mode=3;
		}
		else if(USART_ReceiveData(USART1)==0x33)//前进
		{
			Face_Mode=2;
			Action_Mode=4;
		}
		else if(USART_ReceiveData(USART1)==0x34)//后退
		{
			Face_Mode=2;
			Action_Mode=5;
		}
		else if(USART_ReceiveData(USART1)==0x35)//左转
		{
			Face_Mode=2;
			Action_Mode=6;
		}
		else if(USART_ReceiveData(USART1)==0x36)//右转
		{
			Face_Mode=2;
			Action_Mode=7;
		}
		else if(USART_ReceiveData(USART1)==0x37)//摇摆
		{
			Face_Mode=4;
			Action_Mode=8;
		}
		else if(USART_ReceiveData(USART1)==0x40)//摇尾巴
		{
			WeiBa_Bit^=1;
			Face_Mode=1;
		}
		
		else if(USART_ReceiveData(USART1)==0x41)//向前跳
		{
			Face_Mode=2;
			Action_Mode=10;
		}
		
		else if(USART_ReceiveData(USART1)==0x42)//向后跳
		{
			Face_Mode=2;
			Action_Mode=11;
		}
		else if(USART_ReceiveData(USART1)==0x43)//打招呼
		{
			Face_Mode=6;
			Action_Mode=13;
		}
		else if(USART_ReceiveData(USART1)==0x48)//伸懒腰
		{
			Face_Mode=6;
			Action_Mode=14;
		}
		USART_ClearITPendingBit(USART1,USART_IT_RXNE);
	}
	
}

void USART3_IRQHandler(void)//蓝牙
{
	if(USART_GetITStatus(USART3,USART_IT_RXNE)==SET)//如果接受到
	{
		
		if(USART_ReceiveData(USART3)==0x29)//放松的趴下
		{
			Face_Mode=0;
			Action_Mode=0;
		}
		else if(USART_ReceiveData(USART3)==0x30)//蹲下
		{
			Face_Mode=1;
			Action_Mode=1;
		}
		else if(USART_ReceiveData(USART3)==0x31)//直立
		{
			Face_Mode=5;
			Action_Mode=2;

		}
		else if(USART_ReceiveData(USART3)==0x32)//趴下
		{
			Face_Mode=1;
			Action_Mode=3;
		}
		else if(USART_ReceiveData(USART3)==0x33)//前进
		{
			Face_Mode=2;
			Action_Mode=4;
		}
		else if(USART_ReceiveData(USART3)==0x34)//后退
		{
			Face_Mode=2;
			Action_Mode=5;
		}
		else if(USART_ReceiveData(USART3)==0x35)//左转
		{
			Face_Mode=2;
			Action_Mode=6;
		}
		else if(USART_ReceiveData(USART3)==0x36)//右转
		{
			Face_Mode=2;
			Action_Mode=7;
		}
		else if(USART_ReceiveData(USART3)==0x37)//摇摆
		{
			Face_Mode=4;
			Action_Mode=8;
		}
		else if(USART_ReceiveData(USART3)==0x40)//摇尾巴
		{
			WeiBa_Bit^=1;
			Face_Mode=1;
		}
		
		else if(USART_ReceiveData(USART3)==0x41)//向前跳
		{
			Face_Mode=2;
			Action_Mode=10;
		}
		
		else if(USART_ReceiveData(USART3)==0x42)//向后跳
		{
			Face_Mode=2;
			Action_Mode=11;
		}
		else if(USART_ReceiveData(USART3)==0x43)//打招呼
		{
			Face_Mode=6;
			Action_Mode=13;
		}
		else if(USART_ReceiveData(USART3)==0x48)//伸懒腰
		{
			Face_Mode=6;
			Action_Mode=14;
		}
		USART_ClearITPendingBit(USART3,USART_IT_RXNE);
	}
}