#ifndef __SPI_H
#define __SPI_H

void MYSPI_Write_NSS(uint8_t bitvalue);
void MYSPI_Write_SCK(uint8_t bitvalue);
void MYSPI_Write_MISO(uint8_t bitvalue);
void MYSPI_Write_MOSI(uint8_t bitvalue);
uint8_t MYSPI_Read_MISO(void);
void MYSPI_Init(void);
void MYSPI_Start(void );
void MYSPI_Stop(void );
void MYSPI_SwapByte(uint8_t Byte);

#endif