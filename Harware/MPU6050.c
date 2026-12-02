#include "stm32f10x.h"                  // Device header
#include "MPU6050_REG.h"    
#include "MYI2C.h"  

#define  MPU6050_Address  0xD0

void MPU6050_Write_Reg(uint8_t RegAddress, uint8_t Data)
{
	MYI2C_Start();
	MYI2C_SendByte(MPU6050_Address);
	MYI2C_ReceiveAck();
	MYI2C_SendByte(RegAddress);
	MYI2C_ReceiveAck();
	MYI2C_SendByte(Data);
	MYI2C_ReceiveAck();
	MYI2C_Stop();
}
uint8_t MPU6050_Read_Reg(uint8_t RegAddress)
{
	uint8_t ReceiveData;
	MYI2C_Start();
	MYI2C_SendByte(MPU6050_Address);
	MYI2C_ReceiveAck();
	MYI2C_SendByte(RegAddress);
	MYI2C_ReceiveAck();
	MYI2C_Start();
	MYI2C_SendByte(MPU6050_Address | 0x01);
	MYI2C_ReceiveAck();
	ReceiveData = MYI2C_ReceiveByte();
	MYI2C_SendAck(1);
	MYI2C_Stop();
	return ReceiveData;
}

void MPU6050_Init(void)
{
	MYI2C_Init();
	MPU6050_Write_Reg(MPU6050_PWR_MGMT_1,0x01);
	MPU6050_Write_Reg(MPU6050_PWR_MGMT_2,0x00);
	MPU6050_Write_Reg(MPU6050_SMPLRT_DIV,0x09);
	MPU6050_Write_Reg(MPU6050_CONFIG,0x06);
	MPU6050_Write_Reg(MPU6050_GYRO_CONFIG,0x18);
	MPU6050_Write_Reg(MPU6050_ACCEL_CONFIG,0x18);
}

void MPU6050_GetData(int16_t *Accx,int16_t *Accy,int16_t *Accz,
					int16_t *Gyrox,int16_t *Gyroy,int16_t *Gyroz)
{
	uint16_t Data_H;
	uint16_t Data_L;
	Data_H = MPU6050_Read_Reg(MPU6050_ACCEL_XOUT_H);
	Data_L = MPU6050_Read_Reg(MPU6050_ACCEL_XOUT_L);
	*Accx = (Data_H<<8) | Data_L;
	
	Data_H = MPU6050_Read_Reg(MPU6050_ACCEL_YOUT_H);
	Data_L = MPU6050_Read_Reg(MPU6050_ACCEL_YOUT_L);
	*Accy = (Data_H<<8) | Data_L;
	
	Data_H = MPU6050_Read_Reg(MPU6050_ACCEL_ZOUT_H);
	Data_L = MPU6050_Read_Reg(MPU6050_ACCEL_ZOUT_L);
	*Accz = (Data_H<<8) | Data_L;
	
	Data_H = MPU6050_Read_Reg(MPU6050_GYRO_XOUT_H);
	Data_L = MPU6050_Read_Reg(MPU6050_GYRO_XOUT_L);
	*Gyrox = (Data_H<<8) | Data_L;
	
	Data_H = MPU6050_Read_Reg(MPU6050_GYRO_YOUT_H);
	Data_L = MPU6050_Read_Reg(MPU6050_GYRO_YOUT_L);
	*Gyroy = (Data_H<<8) | Data_L;
	
	Data_H = MPU6050_Read_Reg(MPU6050_GYRO_ZOUT_H);
	Data_L = MPU6050_Read_Reg(MPU6050_GYRO_ZOUT_L);
	*Gyroz = (Data_H<<8) | Data_L;
}
