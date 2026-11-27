#include "alarm.h"

static AlarmState os_state = ALARM_NONE;	//overspeed
static AlarmState us_state = ALARM_NONE;	//underspeed
static uint32_t os_tick = 0;				//超速进入的时刻
static uint32_t us_tick = 0;				//欠速进入的时刻


void Alarm_Update(void)
{
	SigState st;
	uint32_t N;
	const Param_t *p;
	
	st = Measure_GetState();
	N = Measure_GetSpeed();
	p = Param_GetActive();
	
	//处理超速部分	os
	switch(os_state)
	{
		case ALARM_NONE:
			if(st == SIG_RUN && N > p->NH)
			{
				os_state = ALARM_PRE;
				os_tick = HAL_GetTick();
			}
			break;
		case ALARM_PRE:
			if(st != SIG_RUN)
			{
				os_state = ALARM_NONE;	//LOW/OVR 清除 PRE、保持 LOCKPRE 分支st != SIG_RUN回 NONE；LOCK 分支不动
			}
			else if(N < p->NH - p->HYS)
			{	
				os_state = ALARM_NONE;	//满足回差条件，立即解除
			}
			else if(HAL_GetTick() - os_tick >= PRE_CONFIRM_MS)
			{
				os_state = ALARM_LOCK;	//持续5s,锁定
			}
			break;
		case ALARM_LOCK:
		default:
			break;
		/*进入锁定状态之后保持，等待人工复位*/
	}
	
	//处理欠速部分	us
	switch(us_state)
	{
		case ALARM_NONE:
			if(st == SIG_RUN && N < p->NL)
			{
				us_state = ALARM_PRE;
				us_tick = HAL_GetTick();
			}
			break;
		case ALARM_PRE:
			if(st != SIG_RUN)
			{
				us_state = ALARM_NONE;	//LOW/OVR 清除 PRE、保持 LOCKPRE 分支st != SIG_RUN回 NONE；LOCK 分支不动
			}
			else if(N > p->NL + p->HYS)
			{	
				us_state = ALARM_NONE;	//满足回差条件，立即解除
			}
			else if(HAL_GetTick() - us_tick >= PRE_CONFIRM_MS)
			{
				us_state = ALARM_LOCK;	//持续5s,锁定
			}
			break;
		case ALARM_LOCK:
		default:
			break;
	}
	
}


//在运行界面按下B4，发复位请求：满足各自回差才解除
void Alarm_RequestReset(void)
{
	uint32_t N;
	const Param_t *p;
	
	N = Measure_GetSpeed();
	p = Param_GetActive();
	
	if(os_state == ALARM_LOCK && N < p->NH - p->HYS)
	{
		os_state = ALARM_NONE;
	}
	if(us_state == ALARM_LOCK && N > p->NL + p->HYS)
	{
		us_state = ALARM_NONE;
	}
}


AlarmState Alarm_GetOsState(void)
{
	return os_state;
}	

AlarmState Alarm_GetUsState(void)
{
	return us_state;
}	

uint8_t Alarm_HasLock(void)
{
	if(os_state == ALARM_LOCK || us_state == ALARM_LOCK)
			return 1;
	else
			return 0;
}

uint8_t Alarm_HasPre(void)
{
	if(os_state == ALARM_PRE || us_state == ALARM_PRE)
			return 1;
	else
			return 0;
}
	
	
	
	