#include "stm32f10x.h"                  // Device header


uint8_t Face_Mode=5;//上电为两个眼睛表情
uint8_t Action_Mode=2;//上电为站立状态
uint8_t WeiBa_Bit=0;//摇尾巴判断
uint8_t WeiBa_Value=90;   //摇尾巴的compare值
int8_t WeiBa_Dir=1;   //摇尾巴方向判断