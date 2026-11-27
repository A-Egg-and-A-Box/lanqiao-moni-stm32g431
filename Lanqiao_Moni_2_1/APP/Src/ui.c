#include "ui.h"

static PageId s_page = PAGE_RUN;

void Ui_Init(void)
{
	s_page = PAGE_RUN;
}

/* 按当前页面 + 键值分发 */
void Ui_ProcessKey(KeyNum key)
{
	switch(key)
	{
		case KEY1:		/* 界面往复切换 */
			if(s_page == PAGE_RUN)
			{
				Param_EnterConfig();	/* 进组态：缓冲从生效值拷贝 */
				s_page = PAGE_CONF;
			}
			else
			{
				Param_ExitConfig();		/* 退组态：校验后提交生效值 */
				s_page = PAGE_RUN;
			}
			break;
		case KEY2:		/* 仅组态：循环选参 */
			if(s_page == PAGE_CONF)
			{
				Param_NextSelect();
			}
			break;
		case KEY3:		/* 仅组态：参数加 */
			if(s_page == PAGE_CONF)
			{
				Param_Adjust(+1);
			}
			break;
		case KEY4:		/* 组态时参数减，运行时给复位请求 */
			if(s_page == PAGE_CONF)
			{
				Param_Adjust(-1);
			}
			else
			{
				Alarm_RequestReset();
			}
			break;
		default:
			break;
			
	}
}

PageId	Ui_GetPage(void)
{
	return s_page;
}
