#ifndef __ALARM_H__
#define __ALARM_H__

#include "main.h"
#include "measure.h"
#include "param.h"

#define PRE_CONFIRM_MS	5000	/* 预报警持续 5 秒确认锁定 */

typedef enum
{
	ALARM_NONE,	
	ALARM_PRE,		/* 预报警，未满 5 秒确认 */
	ALARM_LOCK		/* 已锁定，只能人工复位 */
	
}AlarmState;


void Alarm_Update(void);
void Alarm_RequestReset(void);
AlarmState Alarm_GetOsState(void);
AlarmState Alarm_GetUsState(void);
uint8_t Alarm_HasLock(void);
uint8_t Alarm_HasPre(void);

#endif
