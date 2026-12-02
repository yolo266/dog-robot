#ifndef __OLED_H
#define __OLED_H
void OLED_WriteCommand(uint8_t command);
void OLED_WriteData(uint8_t *data, uint8_t count);
void OLED_Init(void);
void OLED_SetPosition(uint8_t x, uint8_t page);
void OLED_Clear(void);
void OLED_Update(void);
void OLED_ShowImage(uint8_t x, uint8_t y, uint8_t width, uint8_t height, const uint8_t *img);
void OLED_ClearArea(uint8_t x, uint8_t y, uint8_t width, uint8_t height);
void OLED_ShowChar(uint8_t X, uint8_t Y, char Char, uint8_t FontSize);
void OLED_ShowString(uint8_t X, uint8_t Y, char *String, uint8_t FontSize);
void OLED_Printf(int16_t X, int16_t Y, uint8_t FontSize, char *format, ...);
#endif