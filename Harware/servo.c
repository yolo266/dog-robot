#include "stm32f10x.h"                  // Device header
#include "Delay.h"                  // Device header
#include "SERVO.h"
#include "PWM.h"
void servo_Init()
{
	PWM_Init();
	set_servo_angle1(90);//初始化
	set_servo_angle2(90);
	set_servo_angle3(90);
	set_servo_angle4(90);
	set_servo_angle5(90);
}

void set_servo_angle1(float angle)//左前
{
	PWM_SetCompare1(angle / 180 *2000+ 500);
}
void set_servo_angle2(float angle)//右前
{
	PWM_SetCompare2(angle / 180 *2000+ 500);
}
void set_servo_angle3(float angle)//左后
{
	PWM_SetCompare3(angle / 180 *2000+ 500);
}
void set_servo_angle4(float angle)//右后
{
	PWM_SetCompare4(angle / 180 *2000+ 500);
}
void set_servo_angle5(float angle)//尾巴
{
	PWM_WSetCompare1(angle / 180 *2000+ 500);
}

