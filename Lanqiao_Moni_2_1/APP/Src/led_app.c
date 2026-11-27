#include "led_app.h"

static uint8_t s_blink_on = 0;//0为熄灭 1为点亮
static uint32_t s_blink_tick = 0;

void Led_App_Init(void)
{
	s_blink_on = 0;
	s_blink_tick = HAL_GetTick();
	
}

/* 每 0.2s 翻转一次相位，返回 1 表示此刻应处于"亮"的相位 */
static uint8_t BlinkPhase(void)
{
	uint32_t now = HAL_GetTick();
	if(now - s_blink_tick >= BLINK_HALF_MS)
	{
		s_blink_tick = now;
		s_blink_on = !s_blink_on;
	}
	return s_blink_on;
}


void Led_App_Update(void)
{
	AlarmState os = Alarm_GetOsState();
	AlarmState us = Alarm_GetUsState();
	uint8_t blink = BlinkPhase();
	
	/* LD1：只有信号态为 LOW（欠量程）才常亮 */	
	Led_Set(LED1, (Measure_GetState() == SIG_LOW) ? LED_ON : LED_OFF);
	
	/* LD2：超速 —— 预报警闪 / 锁定常亮 / 清除灭 */
	if(os == ALARM_LOCK)		Led_Set(LED2, LED_ON);
	else if(os == ALARM_PRE)	Led_Set(LED2, blink ? LED_ON : LED_OFF);
	else						Led_Set(LED2, LED_OFF);
	
	/* LD3：欠速 —— 预报警闪 / 锁定常亮 / 清除灭 */
	if(us == ALARM_LOCK)		Led_Set(LED3, LED_ON);
	else if(us == ALARM_PRE)	Led_Set(LED3, blink ? LED_ON : LED_OFF);
	else						Led_Set(LED3, LED_OFF);
	
	/* LD4：任一未确认预报警 → 闪；没有 → 灭 */
	Led_Set(LED4, Alarm_HasPre() ? (blink ? LED_ON : LED_OFF) : LED_OFF);
	
	/* LD5：任一已锁定报警 → 常亮；复位生效后自动灭 */
	Led_Set(LED5, Alarm_HasLock() ? LED_ON : LED_OFF);
	
	/* LD6：组态界面常亮，运行界面熄灭 */
	Led_Set(LED6, (Ui_GetPage() == PAGE_CONF) ? LED_ON : LED_OFF);
	
	/* LD7、LD8：始终熄灭 */
	Led_Set(LED7, LED_OFF);
	Led_Set(LED8, LED_OFF);
	
	Led_Update();
}

