#include "key.h"

static const uint16_t key_pin[4] = 
{
	KEY1_Pin, KEY2_Pin, KEY3_Pin, KEY4_Pin
};

static GPIO_TypeDef * const key_port[4] = 
{
	KEY1_GPIO_Port, KEY2_GPIO_Port, KEY3_GPIO_Port, KEY4_GPIO_Port
};

//读取key的原始电平	按下 = low电平 不用消抖
static KeyNum Key_GetRaw(void)
{
	uint8_t i;
	for(i = 0; i < 4; i ++)
	{
		if(HAL_GPIO_ReadPin(key_port[i], key_pin[i]) == GPIO_PIN_RESET)
		{
			return (KeyNum)(i + 1); //这里+1是为了和KeyNum枚举的KEY1对齐
		}
	}
	return KEY_NONE;
	
}

//消抖+单次触发
KeyNum Key_Scan(void)
{
	static uint8_t key_up = 1;		//1松手，可以接收下次按下; 0已按下，等待松手
	
	KeyNum key = Key_GetRaw();
	
	if(key != KEY_NONE)				//如果有按键按下
	{
		if(key_up)
		{
			HAL_Delay(20);
			if(Key_GetRaw() == key)
			{
				key_up = 0;				//锁住，松手前不重复触发
				return key;
			}
		}
	}
	else	key_up = 1;
	
	return KEY_NONE;
}


