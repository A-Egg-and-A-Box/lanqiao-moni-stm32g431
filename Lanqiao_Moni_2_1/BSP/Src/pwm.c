#include "pwm.h"

//这个放在循环外面
void Pwm_Init(void)
{
	HAL_TIM_PWM_Start(&htim4, TIM_CHANNEL_1);
}

//定义percent范围是5% - 95%
void Pwm_SetDuty(uint8_t percent)
{
	uint32_t ccr;
	
	if(percent > 100U)		percent = 100U;	
	
	ccr = percent * PWM_PERIOD / 100U;
	
	__HAL_TIM_SET_COMPARE(&htim4, TIM_CHANNEL_1, ccr);
	
}

