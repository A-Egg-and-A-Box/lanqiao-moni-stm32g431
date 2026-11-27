#include "Main_Task.h"

float T;
int   TS;
int   D;
int   P;
ModeDef MD;
PageDef page;
float TH;
float TL;
uint8_t temp_init_flag;

void Extern_Init(void)
{
	TS = 35; D = 10; P = 30; MD = MD_AUTO; page = PAGE_MON;
}

void Update_Extreme(void)
{
	if(temp_init_flag == 0)//=0说明第一次采样，给初始值
	{
		TH = T;
		TL = T;
		temp_init_flag = 1;
	}
	else
	{
		if( T > TH )	TH = T;
		if( T < TL )	TL = T;
	}
		
}

void Show(void)
{
	//
}

void Main_Task(void)
{
	//先读温度
	T = Get_Water_T();
	
	//再检测极值
	Update_Extreme();
	
	//按键控制
	Key_Process();
	
	//自动控温
	Control_Pwm();
	
	//LED部分
	Led_Update();
	
	//显示界面
	if(page == PAGE_MON)
	{
		Show_Mon();
	}
	else
	{
		Show_Rec();
	}
	
	HAL_Delay(100);
}


