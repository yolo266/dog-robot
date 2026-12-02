#include "stm32f10x.h"                  // Device header
#include "Delay.h"                  // Device header
#include "Led.h" 
#include "Key.h" 
#include "OLED.h" 
#include "SERVO.h" 
#include "OLEDDATA.h" 
#include "BlueTooth.h" 
#include "Face_MODE.h" 
#include "PetAction.h"
#include "HeadName.h"
#include "pwm.h"

int main(void)
{
		servo_Init();//舵机初始化
		OLED_Init();//OLED初始化
		BlueTooth_Init();//蓝牙初始化
		OLED_ShowImage(0,0,128,64,Face_eyes);
		OLED_Update();
		while(1)
		{	
			/*动作判断*/
			PetAction_Perform();
			/*显示表情*/
			Pet_Face_Mode();
		}
}