#ifndef __MYI2C_H
#define __MYI2C_H

void MYI2C_Write_SCK(uint8_t bitvalue);
void MYI2C_Write_SDA(uint8_t bitvalue);
uint8_t MYI2C_Read_SDA(void);
void MYI2C_Init(void);
void MYI2C_Start(void);
void MYI2C_Stop(void);
void MYI2C_SendByte(uint8_t byte);
uint8_t MYI2C_ReceiveByte(void);
void MYI2C_SendAck(uint8_t ack);
uint8_t MYI2C_ReceiveAck(void);

#endif
