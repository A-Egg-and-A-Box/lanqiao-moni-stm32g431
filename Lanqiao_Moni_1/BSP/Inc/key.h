#ifndef __KEY_H__
#define __KEY_H__

#include "gpio.h"
#include "Main_Task.h"

typedef enum
{
	KEY_NONE,
	KEY1,
	KEY2,
	KEY3,
	KEY4
}KeyNum;

uint8_t Key_Scan(void);
void Key_Process(void);

#endif

