#ifndef __PWM_H__
#define __PWM_H__

#include "tim.h"
#include "Main_Task.h"

void Pwm_Init(void);
void Set_Heat_Compare(uint32_t ccr);
void Set_Beng_Compare(uint32_t ccr);
void Control_Pwm(void);

#endif

