#ifndef __MEASURE_H__
#define __MEASURE_H__

#include "main.h"

#include "speed.h"
#include "param.h"

#define F_LOW		1000	/*频率测量上下限*/
#define F_OVR		5000		

typedef enum
{
	SIG_RUN,
	SIG_LOW,
	SIG_OVR
}SigState;

void Measure_Update(void);
SigState Measure_GetState(void);
uint32_t Measure_GetSpeed(void);

#endif

