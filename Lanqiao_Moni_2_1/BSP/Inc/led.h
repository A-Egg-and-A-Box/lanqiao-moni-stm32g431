#ifndef __LED_H__
#define __LED_H__

#include "main.h"

#define LED_ON		GPIO_PIN_RESET
#define LED_OFF		GPIO_PIN_SET

typedef enum
{
	LED1,
	LED2,
	LED3,
	LED4,
	LED5,
	LED6,
	LED7,
	LED8,
	LED_NUM
}LedId;

void Led_Set(LedId led, GPIO_PinState state);
void Led_Update(void);

#endif
