#ifndef __PWM_H__
#define __PWM_H__

#include "tim.h"

/*ARR = 1000 - 1,一个周期共1000个计数*/
#define PWM_PERIOD		1000U

void Pwm_Init(void);
void Pwm_SetDuty(uint8_t percent);

#endif
