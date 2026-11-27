#include "interlock.h"

static uint8_t s_duty = 0;

void Interlock_Update(void)
{
	const Param_t *p;
	if(Alarm_GetOsState() == ALARM_LOCK || Measure_GetState() == SIG_OVR)
	{
		s_duty = DUTY_STOP;
	}
	else
	{
		p = Param_GetActive();
		s_duty = p->D0;
	}
	Pwm_SetDuty(s_duty);
}

uint8_t Interlock_GetDuty(void)
{
	return s_duty;
}
