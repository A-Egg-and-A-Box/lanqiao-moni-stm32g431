#ifndef __LED_H__
#define __LED_H__

#include "Main_Task.h"

#define	LED_OFF 		GPIO_PIN_SET
#define	LED_ON 			GPIO_PIN_RESET

void Led_Update(void);

#endif

