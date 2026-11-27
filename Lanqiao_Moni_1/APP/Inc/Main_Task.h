#ifndef __MAIN_TASK_H__
#define __MAIN_TASK_H__

#include "pwm.h"
#include "MyADC.h"
#include "key.h"
#include "led.h"
#include "Show.h"


//模式：自动/手动
typedef enum
{
	MD_AUTO,
	MD_MAN
	
}ModeDef;

// 页面：监测页/记录页
typedef enum
{
	PAGE_MON,
	PAGE_REC
}PageDef;

// 全局变量声明
extern float T;
extern int   TS;
extern int   D;
extern int   P;
extern ModeDef MD;
extern PageDef page;
extern float TH;
extern float TL;
extern uint8_t temp_init_flag;  // TH TL 首次初始化标志位


void Extern_Init(void);
void Main_Task(void);

#endif

