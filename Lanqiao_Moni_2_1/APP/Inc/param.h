#ifndef __PARAM_H__
#define __PARAM_H__

#include "main.h"

/*组态界面的参数*/
//给 5 个参数编号起名字,SEL_NUM只是记一下一共几个，不对应实际参数
typedef enum
{
	SEL_NH,
	SEL_NL,
	SEL_HYS,
	SEL_Z,
	SEL_D0,
	SEL_NUM
	
}ParamSel;

/*把要修改的几个参数定义在结构体里面*/
typedef struct
{
	uint32_t NH;	/*超速报警上限*/
	uint32_t NL;	/*低速报警下限*/
	uint32_t HYS;	/*报警回差*/
	uint32_t Z;		/*码盘齿数*/
	uint32_t D0;	/*正常指令占空比*/
	
}Param_t;

void     Param_Init(void);
void     Param_EnterConfig(void);
void     Param_NextSelect(void);
void     Param_Adjust(int8_t dir);      /* dir: +1 加, -1 减 */
void     Param_ExitConfig(void);
ParamSel Param_GetSelect(void);
const Param_t *Param_GetActive(void);
const Param_t *Param_GetBuf(void);

#endif
