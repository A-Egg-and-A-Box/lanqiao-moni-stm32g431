#include "led.h"

//初始灯的状态表，每盏灯的亮灭情况
static GPIO_PinState led_state[LED_NUM] = 
{
	LED_OFF, LED_OFF, LED_OFF, LED_OFF,
	LED_OFF, LED_OFF, LED_OFF, LED_OFF
};
	
//引脚对照表
static const uint16_t led_pin[LED_NUM] = 
{
	LED1_Pin, LED2_Pin, LED3_Pin, LED4_Pin,
	LED5_Pin, LED6_Pin, LED7_Pin, LED8_Pin
};

//端口对照
static GPIO_TypeDef * const led_port[LED_NUM] =
{
	LED1_GPIO_Port, LED2_GPIO_Port, LED3_GPIO_Port, LED4_GPIO_Port,
	LED5_GPIO_Port, LED6_GPIO_Port, LED7_GPIO_Port, LED8_GPIO_Port
};

//改状态
void Led_Set(LedId led, GPIO_PinState state)
{
	if(led < LED_NUM)	led_state[led] = state;
}

//刷新
void Led_Update(void)
{
	//先写电平
	for(uint8_t i = 0; i < LED_NUM; i ++)
	{
		HAL_GPIO_WritePin(led_port[i], led_pin[i], led_state[i]);
	}
	//锁存器脉冲，先高后低
	HAL_GPIO_WritePin(LE_GPIO_Port, LE_Pin, GPIO_PIN_SET);
	HAL_GPIO_WritePin(LE_GPIO_Port, LE_Pin, GPIO_PIN_RESET);
	
}

