#include "pwm.h"

void Pwm_Init(void)
{
	HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_2);
	
	HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_2);	
}

void Set_Heat_Compare(uint32_t ccr)
{
	__HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_2, ccr);
}

void Set_Beng_Compare(uint32_t ccr)
{
	__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_2, ccr);
}


void Control_Pwm(void)
{
	if(MD == MD_AUTO)		//自动模式
	{
		float e = TS - T;
		if(e >= 12)		D = 90;
		else if(e >= 3)	D = 70;
		else			D = 10;
	}
	
	if(D >= 70) P = 60;
	else 		P = 30;
	//将ccr百分比换算
	uint32_t ccr2 = D * 1000 / 100;		//TIM2 ARR=1000 - 1 加热输出
	uint32_t ccr3 = P * 50 	 / 100;		//TIM3 ARR=50 - 1	循环泵
	
	Set_Heat_Compare(ccr2);
	Set_Beng_Compare(ccr3);
}
