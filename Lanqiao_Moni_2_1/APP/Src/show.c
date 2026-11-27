#include "show.h"

static char s_buf[32];
static PageId s_last_page = PAGE_RUN;

/* 从第 start 格（左起 1~20）逐字符写字符串 */
static void Draw_Str(u8 Line, uint8_t start, const char *s)
{
	uint8_t g = start;
	while (*s != '\0')
	{
		LCD_DisplayChar(Line, 319 - 16 * (g - 1), (uint8_t)*s);
		g++;
		s++;
	}
}

/* 信号态 → 字符串 */
static const char *StText(SigState st)
{
	switch(st)
	{
		case SIG_LOW:		return "LOW";
		case SIG_OVR:		return "OVR";
		default:			return "RUN";
	}
}

/* 报警态 → 字符串：超速优先，其次欠速，都无则 NONE */
static const char *AlmText(void)
{
	if(Alarm_GetOsState() != ALARM_NONE)
	{
		return "OS";
	}
	if(Alarm_GetUsState() != ALARM_NONE)
	{
		return "US";
	}
	
	return "NONE";
}

/* 组态某一行；当前选中行反白（黑字白底），其余白字黑底 */
static void Draw_ConfRow(u8 Line, uint8_t start, ParamSel id, ParamSel sel, const char *text)
{
	if(id == sel)
	{
		LCD_SetTextColor(Black);
		LCD_SetBackColor(White);
	}
	else
	{
		LCD_SetTextColor(White);
		LCD_SetBackColor(Black);		
	}
	
	LCD_ClearLine(Line);
	Draw_Str(Line, start, text);

	LCD_SetTextColor(White);
	LCD_SetBackColor(Black);
}

/* 运行界面 SPEED */
static void Draw_RUN(void)
{
	LCD_SetTextColor(White);
	LCD_SetBackColor(Black);

	LCD_ClearLine(Line1);
	Draw_Str(Line1, 9, "SPEED");
	
	LCD_ClearLine(Line3);
	sprintf(s_buf, "N=%d  RPM", Measure_GetSpeed());
	Draw_Str(Line3, 8, s_buf);
	
	LCD_ClearLine(Line4);
	sprintf(s_buf, "ST=%s", StText(Measure_GetState()));
	Draw_Str(Line4, 7, s_buf);
	
	LCD_ClearLine(Line5);
	sprintf(s_buf, "ALM=%s", AlmText());
	Draw_Str(Line5, 6, s_buf);
	
	LCD_ClearLine(Line6);
	sprintf(s_buf, "D=%d %%", Interlock_GetDuty());
	Draw_Str(Line6, 8, s_buf);
	
}

/* 组态界面 CONF（显示缓冲 buf，选中项反白） */
static void Draw_Conf(void)
{
	LCD_SetTextColor(White);
	LCD_SetBackColor(Black);
	
	LCD_ClearLine(Line1);
	Draw_Str(Line1, 9, "CONF");
	
	const Param_t *b = Param_GetBuf();
	ParamSel sel = Param_GetSelect();
	
	sprintf(s_buf, "NH=%d  RPM", b->NH);
	Draw_ConfRow(Line3, 7, SEL_NH, sel, s_buf);
	
	sprintf(s_buf, "NL=%d  RPM", b->NL);
	Draw_ConfRow(Line4, 7, SEL_NL, sel,s_buf);
	
	sprintf(s_buf, "HYS=%d  RPM", b->HYS);
	Draw_ConfRow(Line5, 6, SEL_HYS, sel,s_buf);
	
	sprintf(s_buf, "Z=%d", b->Z);
	Draw_ConfRow(Line6, 8, SEL_Z, sel,s_buf);
	
	sprintf(s_buf, "D=%d %%", b->D0);
	Draw_ConfRow(Line7, 7, SEL_D0, sel,s_buf);
	
}

void Show_Init(void)
{
	LCD_SetTextColor(White);
	LCD_SetBackColor(Black);
	LCD_Clear(Black);
	s_last_page = PAGE_RUN;
	
}

void Show_Update(void)
{
	static uint32_t s_last_tick = 0;
	PageId page = Ui_GetPage();
	uint32_t now = HAL_GetTick();
	
	if(page != s_last_page)
	{
		LCD_Clear(Black);
		s_last_page = page;
		s_last_tick = now - 100;  
	}
	if(now - s_last_tick < 80)		return;
	s_last_tick = now;
	if(page == PAGE_RUN)	Draw_RUN();
	else					Draw_Conf();
	
}

