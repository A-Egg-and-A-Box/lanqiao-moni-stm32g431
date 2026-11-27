#include "key.h"

static uint8_t Key_ReadRaw(void)//读取初始值
{
	if(HAL_GPIO_ReadPin(B1_GPIO_Port, B1_Pin) == GPIO_PIN_RESET) return KEY1;
	if(HAL_GPIO_ReadPin(B2_GPIO_Port, B2_Pin) == GPIO_PIN_RESET) return KEY2;
	if(HAL_GPIO_ReadPin(B3_GPIO_Port, B3_Pin) == GPIO_PIN_RESET) return KEY3;
	if(HAL_GPIO_ReadPin(B4_GPIO_Port, B4_Pin) == GPIO_PIN_RESET) return KEY4;
	
	return KEY_NONE;
}


uint8_t Key_Scan(void)
{
	static uint8_t key_up = 1;		// 1 = 处于松开状态，下次可触发
	uint8_t key = Key_ReadRaw();
	if(key != KEY_NONE)
	{
		if(key_up)
		{
			HAL_Delay(20);//消抖
			if(Key_ReadRaw() == key)
			{
				key_up = 0;//标记按键按下，等松手前不触发
				return key;
			}
		}
			
	}
	else key_up = 1;
	
	return KEY_NONE;
}


void Key_Process(void)
{
	uint8_t key = Key_Scan();
	
	switch(key)
	{
		case KEY1:		/*定义为“加”按键*/
		if(page == PAGE_MON)
		{
			if(MD == MD_AUTO)
			{
				if(TS < 45)	TS += 2;	//监控 自动模式下 按一次按键 TS +2 TS范围21 - 45
			}
			else
			{
				if(D < 90)	D += 10;	//手动模式 加10%占空比 上限 90%
			}
		}
		else		//record记录模式,清除极值
		{
			TL = T;
			TH = T;
		}
		break;
		
		case KEY2:		/*定义为“减”按键*/
		if(page == PAGE_MON)
		{
			if(MD == MD_AUTO)
			{
				if(TS > 21)	TS -= 2;	//监控 自动模式下 按一次按键 TS -2 TS范围21 - 45
			}
			else
			{
				if(D > 10)	D -= 10;	//手动模式 减10%占空比 下限 10%
			}
		}
		break;	
		
		case KEY3:		/*定义为“模式”按键*/
		if(MD == MD_AUTO)
		{
			MD = MD_MAN;
			D = 10;			//切换为手动模式时，D设置为10%
		}
		else
		{
			MD = MD_AUTO;
		}
		break;
		
		case KEY4:		/*定义为“界面”按键*/
		if(page == PAGE_MON)
		{
			page = PAGE_REC;
		}
		else
		{
			page = PAGE_MON;
		}
		break;
		
		default:	break;
	}
}
