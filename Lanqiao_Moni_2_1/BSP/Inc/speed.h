#ifndef __SPEED_H__
#define __SPEED_H__

#include "tim.h"

/*TIM2 计数时钟：80MHz / (PSC = 80 - 1) = 1MHz, 1us记一次数*/
#define TIMER_CLK_HZ			1000000U
#define TIMER_MAX_COUNTER		0xFFFFFFFFU

void Speed_Init(void);
uint32_t Speed_GetPeriod(void);
uint32_t Speed_GetFreq(void);
void HAL_TIM_IC_CaptureCallback(TIM_HandleTypeDef *htim);

#endif
