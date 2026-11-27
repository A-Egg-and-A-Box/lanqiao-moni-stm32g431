#include "Show.h"

char buf[32];

/* 从第 start 格（1~20，左起）开始，从左往右逐字符写字符串。
   每字符宽 16 像素；本屏 Column 越大越靠左，第 g 格对应 319 - 16*(g-1)。 */
static void Draw_Str(u8 Line, uint8_t start, const char *s)
{
	uint8_t g = start;
	while(*s != '\0')
	{
		LCD_DisplayChar(Line, 319 - 16 * (g - 1), (uint8_t)*s);
		g++;
		s++;
	}
}

void Show_Mon(void)
{
	LCD_ClearLine(Line1);
	sprintf(buf, "MON");
	Draw_Str(Line1, 9, buf);

	LCD_ClearLine(Line3);
	sprintf(buf, "T = %.1f", T);
	Draw_Str(Line3, 8, buf);

	LCD_ClearLine(Line4);
	sprintf(buf, "TS = %d", TS);
	Draw_Str(Line4, 7, buf);

	LCD_ClearLine(Line5);
	sprintf(buf, "D = %d%%", D);
	Draw_Str(Line5, 8, buf);
	
	LCD_ClearLine(Line6);
	sprintf(buf, "P = %d%%", P);
	Draw_Str(Line6, 8, buf);

	LCD_ClearLine(Line7);
	sprintf(buf, "MD = %s", (MD == MD_AUTO) ? "AUTO" : "MAN");
	Draw_Str(Line7, 7, buf);
}

void Show_Rec(void)
{
	LCD_ClearLine(Line1);
	sprintf(buf, "REC");
	Draw_Str(Line1, 9, buf);

	LCD_ClearLine(Line3);
	sprintf(buf, "TH = %.1f", TH);
	Draw_Str(Line3, 7, buf);

	LCD_ClearLine(Line4);
	sprintf(buf, "TL = %.1f", TL);
	Draw_Str(Line4, 7, buf);

	//清掉 MON 用到、REC 用不到的行 
	LCD_ClearLine(Line5);
	LCD_ClearLine(Line6);
	LCD_ClearLine(Line7);
}
