#ifndef __BLUETOOTH_H
#define __BLUETOOTH_H
//extern uint8_t USART_RxPacket[];
//extern uint8_t USART_TxPacket[];
//extern char USART_RxPacket[];
void BlueTooth_Init(void);
//void USART3_IRQHandler(void);
//uint8_t USART_GetFlag(void);
//void BlueTooth_SedByte(uint8_t Byte);
//void USART_SedArry(char *Arry,uint8_t Length);
//void USART_SedString(char *String);
//uint16_t POW(uint32_t X, uint32_t Y);
//void BlueTooth_SedNum(uint16_t Num, uint16_t Length);
//int fputc(int ch, FILE *f);
//void USART_Printf(char *format, ...);
//void USART_SendPacket(void);
void USART3_IRQHandler(void);
void USART1_IRQHandler(void);
#endif