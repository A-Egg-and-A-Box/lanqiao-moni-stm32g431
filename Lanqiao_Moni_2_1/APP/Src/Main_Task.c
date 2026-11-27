#include "Main_Task.h"

void Main_Task(void)
{
	KeyNum key;
	
	key = Key_Scan();
	Ui_ProcessKey(key);
	
	Measure_Update();
	Alarm_Update();
	Interlock_Update();
	Show_Update();
	Led_App_Update();
}

