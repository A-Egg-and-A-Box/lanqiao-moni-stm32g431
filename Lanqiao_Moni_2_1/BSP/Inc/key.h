#ifndef __KEY_H__
#define	__KEY_H__

#include "main.h"
#include "led.h"

typedef enum
{
	KEY_NONE,
	KEY1,
	KEY2,
	KEY3,
	KEY4,
	
}KeyNum;

KeyNum Key_Scan(void);
	
#endif
