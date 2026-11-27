#include "param.h"

/* 参数的下限、上限、步长，下标与ParamSel对齐 */
typedef struct
{
	int32_t min;
	int32_t max;
	int32_t step;
	
}ParamLimit_t;

static const ParamLimit_t limit[SEL_NUM] = 
{
	{1000, 15000, 100},			//NH
	{ 500,  9000, 100},			//NL
	{  50,   500,  50},			//HYS
	{  10,    60,   1},			//Z
	{   5,    95,   5},			//D0
	
};

//默认组态参数，只读的值
static Param_t active = {8000, 4000, 200, 20, 45};

/*组态编辑缓冲*/
static Param_t buf;//编辑数组

/*当前所选行*/
static ParamSel	sel = SEL_NH;

/*按所选行从buff取值*/
static int32_t GetBuff(ParamSel s)
{
	switch(s)
	{
		case SEL_NH:
			return buf.NH;
		case SEL_NL:
			return buf.NL;
		case SEL_HYS:
			return buf.HYS;
		case SEL_Z:
			return buf.Z;
		case SEL_D0:
			return buf.D0;
		
		default:
			return 0;
	}
}

/*按选择项给buff赋值*/
static void SetBuff(ParamSel s,int32_t v)
{
	switch(s)
	{
		case SEL_NH:
			buf.NH = v;
			break;
		case SEL_NL:
			buf.NL = v;
			break;
		case SEL_HYS:
			buf.HYS = v;
			break;
		case SEL_Z:
			buf.Z = v;
			break;
		case SEL_D0:
			buf.D0 = v;
			break;
		default:
			break;
	}
}

/*参数约束：NH-HYS > NL+HYS*/
static uint8_t Param_IsValid(const Param_t *p)
{
	return (p->NH - p->HYS) > (p->NL + p->HYS);
}


void Param_Init(void)
{
	buf = active;
}

/*进入组态：缓冲从生效值拷贝，选中行回到NH*/
void Param_EnterConfig(void)
{
	buf = active;
	sel = SEL_NH;
}

/*B2:参数循环 NH->NL->HYS->Z->D0->NH*/
void Param_NextSelect(void)
{
	if (sel == SEL_D0)
    {
        sel = SEL_NH;          /* 已经是最后一行，回到第一行 */
    }
    else
    {
        sel = (ParamSel)(sel + 1);
    }
}

/* B3/B4：对当前选中项加/减，越界或违反约束则撤销 */
void Param_Adjust(int8_t dir)
{
	int32_t old_val;
	int32_t next_val;
	const ParamLimit_t *lim;
	
	if(sel >= SEL_NUM)		return;
	
	lim = &limit[sel];
	old_val = GetBuff(sel);
	next_val = old_val + dir * lim->step;
	
	/*单项范围检测*/
	if(next_val < lim->min || next_val > lim->max)		return;
	
	SetBuff(sel, next_val);
	
	/*参数约束校验,不满足时不修改*/
	if(Param_IsValid(&buf) == 0)		SetBuff(sel, old_val);
}

/* 退出组态：缓冲合法才提交到生效值，否则丢弃缓冲 */
void Param_ExitConfig(void)
{
	if(Param_IsValid(&buf))			active = buf;	
	//结构体可以直接整体赋值，相当于把 buf 里五个值一次性拷给 active
}

ParamSel Param_GetSelect(void)
{
	return sel;
}

const Param_t *Param_GetActive(void)	//返回生效参数的地址
{
	return &active;
}

const Param_t *Param_GetBuf(void)	//返回修改参数的地址
{
	return &buf;
}
