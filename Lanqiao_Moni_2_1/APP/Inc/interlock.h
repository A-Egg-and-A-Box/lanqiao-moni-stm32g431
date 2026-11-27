#ifndef __INTERLOCK_H__
#define __INTERLOCK_H__

#include "main.h"

#include "alarm.h"
#include "measure.h"
#include "param.h"
#include "pwm.h"

#define DUTY_STOP		5		/*停机时占空比为5%*/

void Interlock_Update(void);
uint8_t Interlock_GetDuty(void);

#endif

