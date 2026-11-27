#include "led.h"

void Led_Update(void)
{
	//LD1, D >= 70常亮, < 70 熄灭 加热指示
	if(D >= 70)
	{
		HAL_GPIO_WritePin(LD1_GPIO_Port, LD1_Pin, LED_ON);
	}
	else
	{
		HAL_GPIO_WritePin(LD1_GPIO_Port, LD1_Pin, LED_OFF);
	}
	
	//LD2, 恒温指示，自动模式且|TS-T| < 5 时常亮， 其余熄灭
	if(MD == MD_AUTO && (TS - T < 5 && TS - T > -5))
	{
		HAL_GPIO_WritePin(LD2_GPIO_Port, LD2_Pin, LED_ON);
	}
	else
	{
		HAL_GPIO_WritePin(LD2_GPIO_Port, LD2_Pin, LED_OFF);
	}

	
	//LD3, 手动模式长亮，自动模式熄灭
	if(MD == MD_MAN)
	{
		HAL_GPIO_WritePin(LD3_GPIO_Port, LD3_Pin, LED_ON);
	}
	else
	{
		HAL_GPIO_WritePin(LD3_GPIO_Port, LD3_Pin, LED_OFF);
	}
	
	//LD4, 记录界面常亮，监控界面熄灭
	if(page == PAGE_REC)
	{
		HAL_GPIO_WritePin(LD4_GPIO_Port, LD4_Pin, LED_ON);
	}
	else
	{
		HAL_GPIO_WritePin(LD4_GPIO_Port, LD4_Pin, LED_OFF);
	}
	
	// LD5~LD8 全灭
	HAL_GPIO_WritePin(LD5_GPIO_Port, LD5_Pin, LED_OFF);
	HAL_GPIO_WritePin(LD6_GPIO_Port, LD6_Pin, LED_OFF);
	HAL_GPIO_WritePin(LD7_GPIO_Port, LD7_Pin, LED_OFF);
	HAL_GPIO_WritePin(LD8_GPIO_Port, LD8_Pin, LED_OFF);

	// 锁存脉冲：打开 573 把 PC8~15 数据打入，再关闭锁存保持
	HAL_GPIO_WritePin(Latch_GPIO_Port, Latch_Pin, GPIO_PIN_SET);
	HAL_GPIO_WritePin(Latch_GPIO_Port, Latch_Pin, GPIO_PIN_RESET);
}


