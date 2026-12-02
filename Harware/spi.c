#include "stm32f10x.h"                  // Device header
#include "Delay.h" 

void MYSPI_Write_NSS(uint8_t bitvalue)
{
	GPIO_WriteBit(GPIOA, GPIO_Pin_4, (BitAction)bitvalue);
}
void MYSPI_Write_SCK(uint8_t bitvalue)
{
	GPIO_WriteBit(GPIOA, GPIO_Pin_5, (BitAction)bitvalue);
}
void MYSPI_Write_MISO(uint8_t bitvalue)
{
	GPIO_WriteBit(GPIOA, GPIO_Pin_6, (BitAction)bitvalue);
}
void MYSPI_Write_MOSI(uint8_t bitvalue)
{
	GPIO_WriteBit(GPIOA, GPIO_Pin_7, (BitAction)bitvalue);
}
uint8_t MYSPI_Read_MISO(void)
{
	uint8_t bitvalue;
	bitvalue = GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_6);
	return bitvalue;
}
void MYSPI_Init(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_SPI1,ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);
	
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode=GPIO_Mode_AF_PP;
	GPIO_InitStructure.GPIO_Pin=GPIO_Pin_4 | GPIO_Pin_5 | GPIO_Pin_7;
	GPIO_InitStructure.GPIO_Speed=GPIO_Speed_50MHz;
	GPIO_Init(GPIOA,&GPIO_InitStructure);
	
	GPIO_InitStructure.GPIO_Mode=GPIO_Mode_IPU;
	GPIO_InitStructure.GPIO_Pin=GPIO_Pin_6;
	GPIO_InitStructure.GPIO_Speed=GPIO_Speed_50MHz;
	GPIO_Init(GPIOA,&GPIO_InitStructure);

	MYSPI_Write_NSS(1);
	MYSPI_Write_SCK(0);
	
	
}

void MYSPI_Start(void )
{
	MYSPI_Write_NSS(0);
}

void MYSPI_Stop(void )
{
	MYSPI_Write_NSS(1);
}

uint8_t MYSPI_SwapByte(uint8_t Byte)
{
	uint8_t ReceiveByte = 0x00;
	for(uint8_t i = 0; i<8;i++)
	{
		MYSPI_Write_MOSI(Byte & (0x80>>i));
		MYSPI_Write_SCK(1);	
		if(MYSPI_Read_MISO() == 1)
		{
			ReceiveByte = ReceiveByte | (0x80>>i);
		}
		MYSPI_Write_SCK(0);
	}	
	return ReceiveByte;
}
