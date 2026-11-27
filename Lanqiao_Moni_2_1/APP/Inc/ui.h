#ifndef __UI_H__
#define	__UI_H__

#include "main.h"

#include "key.h"
#include "alarm.h"
#include "param.h"

typedef enum
{
	PAGE_RUN,	/*运行界面*/
	PAGE_CONF	/*组态界面*/
	
}PageId;

void Ui_Init(void);
void Ui_ProcessKey(KeyNum key);
PageId	Ui_GetPage(void);

#endif

