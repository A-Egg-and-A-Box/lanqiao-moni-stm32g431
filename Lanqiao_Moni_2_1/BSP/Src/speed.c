#include "speed.h"

/*中断写值，主循环读值*/
static volatile uint32_t s_period_us = 0U;
static volatile uint32_t s_freq_hz= 0U;
static uint32_t s_last_cap = 0U;
static uint8_t s_first_cap = 1U;


//启动输入捕获
void Speed_Init(void)
{
	HAL_TIM_IC_Start_IT(&htim2, TIM_CHANNEL_1);
}

uint32_t Speed_GetPeriod(void)
{
	return s_period_us;
}

uint32_t Speed_GetFreq(void)
{
	return s_freq_hz;
}

//HAL的弱定义回调
void HAL_TIM_IC_CaptureCallback(TIM_HandleTypeDef *htim)
{
	uint32_t now;
	uint32_t diff;
	
	if(htim->Instance != TIM2)		return;		//先确认这次中断是 TIM2 产生的；以后若别的定时器也用回调，这里用来区分
	
	now = __HAL_TIM_GET_COMPARE(&htim2, TIM_CHANNEL_1);	//读出本次上升沿时刻，计数器 CNT 走到了多少
	
	if(s_first_cap)	//第一次进来时，没有上一次可比，只把当前值记成基准，直接返回
	{
		s_last_cap = now;
		s_first_cap = 0U;
		return;
	}
	
	diff = now - s_last_cap;	//本次值 − 上次值 = 两个上升沿之间隔了多少个计数
	s_last_cap = now;			//把本次值存下来，留给下一次当上次值
	
	if(diff > 0U)
	{
		s_period_us = diff;
		s_freq_hz = TIMER_CLK_HZ / diff;
		//1 个计数 = 1µs，所以 diff 就是周期；再用=1,000,000/T算出频率
	}
}
