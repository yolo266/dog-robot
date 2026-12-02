#include "stm32f10x.h"                  // Device header
#include "Delay.h"                  // Device header

void MYI2C_Write_SCK(uint8_t bitvalue)
{
	GPIO_WriteBit(GPIOB, GPIO_Pin_8, (BitAction)bitvalue);
	Delay_us(2);
}
void MYI2C_Write_SDA(uint8_t bitvalue)
{
	GPIO_WriteBit(GPIOB, GPIO_Pin_9, (BitAction)bitvalue);
	Delay_us(2);
}
uint8_t MYI2C_Read_SDA(void)
{
	uint8_t bitvalue;
	bitvalue = GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_9);
	return bitvalue;
}
void MYI2C_Init(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE); // 
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_8 | GPIO_Pin_9; // pin 8 为SCK，pin 9 为SDA
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_OD; // 
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz; //
	GPIO_Init(GPIOB,&GPIO_InitStructure);
	GPIO_SetBits(GPIOB, GPIO_Pin_8 | GPIO_Pin_9); //
}

void MYI2C_Start(void)
{
	MYI2C_Write_SDA(1);
	MYI2C_Write_SCK(1);
	MYI2C_Write_SDA(0);
	MYI2C_Write_SCK(0);
}

void MYI2C_Stop(void)
{
	MYI2C_Write_SDA(0);
	MYI2C_Write_SCK(1);
	MYI2C_Write_SDA(1);
}

void MYI2C_SendByte(uint8_t byte)
{
	for (uint8_t i = 0; i < 8; i++)
	{
		MYI2C_Write_SDA(byte & (0x80 >> i));
		MYI2C_Write_SCK(1);
		MYI2C_Write_SCK(0);
	}
}

uint8_t MYI2C_ReceiveByte(void)
{
	uint8_t byte = 0x00;
	MYI2C_Write_SDA(1);
	for (uint8_t i = 0; i < 8; i++)
	{
		MYI2C_Write_SCK(1);
		if (MYI2C_Read_SDA() == 1)
		{
			byte |= (0x80 >> i);
		}
		MYI2C_Write_SCK(0);
	}
	return byte;
}
void MYI2C_SendAck(uint8_t ack)
{
	MYI2C_Write_SDA(ack);
	MYI2C_Write_SCK(1);
	MYI2C_Write_SCK(0);
}

uint8_t MYI2C_ReceiveAck(void)
{
	MYI2C_Write_SDA(1);
	MYI2C_Write_SCK(1);
	uint8_t ack = MYI2C_Read_SDA();
	MYI2C_Write_SCK(0);
	return ack;
}

