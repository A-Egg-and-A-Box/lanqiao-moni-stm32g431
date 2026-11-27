#include "measure.h"

static SigState s_state = SIG_LOW;	//当前信号态
static uint32_t N = 0;				//当前转速	RPM

void Measure_Update(void)
{
	uint32_t f, z;
	const Param_t *p;
	
	f = Speed_GetFreq();	//取脉冲频率
	p = Param_GetActive();	//取生效参数
	
	if(p->Z > 0)	z = p->Z;
	else			z = 1;		//不让z为0作为被除数
	
	if(f < F_LOW)
	{
		s_state = SIG_LOW;
		N = 0;
	}
	else if(f > F_OVR)
	{
		s_state = SIG_OVR;
		N = 60 * F_OVR / z;
	}
	else
	{
		s_state = SIG_RUN;
		N = 60 * f / z;
	}
	
}

SigState Measure_GetState(void)
{
	return s_state;
}

uint32_t Measure_GetSpeed(void)
{
	return N;
}
