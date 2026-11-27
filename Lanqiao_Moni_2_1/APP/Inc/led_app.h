#ifndef __LED_APP_H__
#define __LED_APP_H__

#define BLINK_HALF_MS	200 /*0.2s间隔切换*/

#include "main.h"
#include "led.h"
#include "alarm.h"
#include "measure.h"
#include "ui.h"

void Led_App_Init(void);
void Led_App_Update(void);

#endif

