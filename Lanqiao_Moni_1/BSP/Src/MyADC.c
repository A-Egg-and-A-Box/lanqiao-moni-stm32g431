#include "MyADC.h"

void MyADC_Init(void)
{
	HAL_ADCEx_Calibration_Start(&hadc1, ADC_SINGLE_ENDED);//上电后建议先校准
	HAL_ADC_Start(&hadc1);
}

float Get_Water_T(void)
{
	static float last_T = 0;
	HAL_StatusTypeDef ADC_Con;
	float U = 0;
	uint32_t raw;

	ADC_Con = HAL_ADC_PollForConversion(&hadc1, 10);
	if( ADC_Con == HAL_OK )//超时状态检测
	{
		raw = HAL_ADC_GetValue(&hadc1);
		U = 3.3f * raw / 4095.0f;
		last_T = 50.0f * U / 3.3f;

		return last_T;
	}
	else return last_T;
}
