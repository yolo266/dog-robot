#include "stm32f10x.h"                  // Device header
#include "HeadName.h"  
#include "Servo.h" 
#include "Delay.h" 
//1左前 //2右前
//3左后 //4右后
//void set_servo_angle1(float angle);

void Pet_Action_SwingTail(void)//摇尾巴
{
	Delay_ms(60);
	while(WeiBa_Bit)//若方向为正方向
	{
		if(WeiBa_Dir)
		{
			for(uint8_t i=WeiBa_Value;i<150;i++)
			{
			 WeiBa_Value=i;
			 set_servo_angle5(i);
			 Delay_ms(6);
			 if(WeiBa_Bit!=1)break;	
			 if(Action_Mode!=9) break;
			}
			WeiBa_Dir=0;
			if(Action_Mode!=9) break;
		}
		else //若方向为负方向
		{
			for(uint8_t i=WeiBa_Value;i>30;i--)
			{
			  WeiBa_Value=i;
			  set_servo_angle5(i);
			  Delay_ms(6);
			  if(WeiBa_Bit!=1)break;
			  if(Action_Mode!=9) break;
			}
			WeiBa_Dir=1;
			if(Action_Mode!=9) break;
		}
		Delay_ms(60);
	}
}

void Pet_Action_RelaxDowm(void)//放松趴下
{
		set_servo_angle1(20);
		set_servo_angle2(160);
		Delay_ms(100);
		set_servo_angle3(160);
		set_servo_angle4(20);
		Action_Mode=9;
}

void Pet_Action_StayUp(void)//站立
{
		set_servo_angle1(90);
		set_servo_angle2(90);
		Delay_ms(100);
		set_servo_angle3(90);
		set_servo_angle4(90);
		Action_Mode=9;
}
void Pet_Action_GetDowm(void)//趴下
{
		set_servo_angle1(20);
		set_servo_angle2(20);
		Delay_ms(100);
		set_servo_angle3(20);
		set_servo_angle4(20);
		Action_Mode=9;
}
void Pet_Action_ForWard(void)//向前
{
	while(Action_Mode ==4)
	{
		set_servo_angle2(135);
		set_servo_angle3(45);
		Delay_ms(100);
		if(Action_Mode != 4)break;
		set_servo_angle1(135);
		set_servo_angle4(45);
		Delay_ms(100);
		if(Action_Mode != 4)break;
		set_servo_angle2(90);
		set_servo_angle3(90);
		Delay_ms(100);
		if(Action_Mode != 4)break;
		set_servo_angle1(90);
		set_servo_angle4(90);
		Delay_ms(100);
		if(Action_Mode != 4)break;
		set_servo_angle1(45);
		set_servo_angle4(135);
		Delay_ms(100);
		if(Action_Mode != 4)break;
		set_servo_angle2(45);
		set_servo_angle3(135);
		Delay_ms(100);
		if(Action_Mode != 4)break;
		set_servo_angle2(90);
		set_servo_angle3(90);
		Delay_ms(100);
		if(Action_Mode != 4)break;
		set_servo_angle1(90);
		set_servo_angle4(90);
		Delay_ms(100);
	}
}
void Pet_Action_AfterWord(void)//后退
{
	while(Action_Mode ==5)
	{
		set_servo_angle2(45);
		set_servo_angle3(135);
		Delay_ms(100);
		if(Action_Mode != 5)break;
		set_servo_angle1(45);
		set_servo_angle4(135);
		Delay_ms(100);
		if(Action_Mode != 5)break;
		set_servo_angle2(90);
		set_servo_angle3(90);
		Delay_ms(100);
		if(Action_Mode != 5)break;
		set_servo_angle1(90);
		set_servo_angle4(90);
		Delay_ms(100);
		if(Action_Mode != 5)break;
		set_servo_angle1(135);
		set_servo_angle4(45);
		Delay_ms(100);
		if(Action_Mode != 5)break;
		set_servo_angle2(135);
		set_servo_angle3(45);
		Delay_ms(100);
		if(Action_Mode != 5)break;
		set_servo_angle2(90);
		set_servo_angle3(90);
		Delay_ms(100);
		if(Action_Mode != 5)break;
		set_servo_angle1(90);
		set_servo_angle4(90);
		Delay_ms(100);
	}
}

void Pet_Action_TurnLeft(void)//左转
{
	while(Action_Mode ==6)
	{
		set_servo_angle1(135);
		set_servo_angle4(135);
		Delay_ms(100);
		if(Action_Mode != 6)break;
		set_servo_angle2(45);
		set_servo_angle3(45);
		Delay_ms(100);
		if(Action_Mode != 6)break;
		set_servo_angle1(90);
		set_servo_angle4(90);
		Delay_ms(100);
		if(Action_Mode != 6)break;
		set_servo_angle2(90);
		set_servo_angle3(90);
		Delay_ms(100);
	}
}
void Pet_Action_TurnRight(void)//右转
{
	while(Action_Mode ==7)
	{
		set_servo_angle2(45);
		set_servo_angle3(45);
		Delay_ms(100);
		if(Action_Mode != 7)break;
		set_servo_angle1(135);
		set_servo_angle4(135);
		Delay_ms(100);
		if(Action_Mode != 7)break;
		set_servo_angle2(90);
		set_servo_angle3(90);
		Delay_ms(100);
		if(Action_Mode != 7)break;
		set_servo_angle1(90);
		set_servo_angle4(90);
		Delay_ms(100);
	}
}

void Pet_Action_Swing(void)//摇摆
{
	while(Action_Mode ==8)
	{
		set_servo_angle1(45);
		set_servo_angle2(135);
		set_servo_angle3(45);
		set_servo_angle4(135);
		Delay_ms(100);
		if(Action_Mode != 8)break;
		set_servo_angle1(90);
		set_servo_angle2(90);
		set_servo_angle3(90);
		set_servo_angle4(90);
		Delay_ms(100);
		if(Action_Mode != 8)break;
		set_servo_angle1(135);
		set_servo_angle2(45);
		set_servo_angle3(135);
		set_servo_angle4(45);
		Delay_ms(100);
		if(Action_Mode != 8)break;
		set_servo_angle1(90);
		set_servo_angle2(90);
		set_servo_angle3(90);
		set_servo_angle4(90);
		Delay_ms(100);
	}
}
void Pet_Ation_Hello(void)//打招呼
{
	while(Action_Mode ==13)
	{
		set_servo_angle2(100);
		Delay_ms(10);
		set_servo_angle2(130);
		Delay_ms(10);
		set_servo_angle2(150);
		Delay_ms(10);
	}
}
void PetAction_Perform(void)
{
		if(Action_Mode==0){Pet_Action_RelaxDowm();}//放松趴下
		//else if(Action_Mode==1){Action_sit();}//坐下
		else if(Action_Mode==2){Pet_Action_StayUp();}//站立
		else if(Action_Mode==3){Pet_Action_GetDowm();}//趴下
		else if(Action_Mode==4){Pet_Action_ForWard();}//前进
		else if(Action_Mode==5){Pet_Action_AfterWord();}//后退
		else if(Action_Mode==6){Pet_Action_TurnLeft();}//左转
		else if(Action_Mode==7){Pet_Action_TurnRight();}//右转
		else if(Action_Mode==8){Pet_Action_Swing();}//摇摆
		else if(Action_Mode==9){Pet_Action_SwingTail();}//摇尾巴
		//else if(Action_Mode==10){Action_JumpU();}//前跳
		//else if(Action_Mode==11){Action_JumpD();}//后跳
		//else if(Action_Mode==12){Action_upright2();}//站立方式2
		else if(Action_Mode==13){Pet_Ation_Hello();}//打招呼
		//else if(Action_Mode==14){Action_stretch();}//伸懒腰
		//else if(Action_Mode==15){Action_Lstretch();}//后腿拉伸
}