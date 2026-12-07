#include "stm32f10x.h"                  // Device header
#include "variable.h"
void AD_Init(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA ,ENABLE );
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_ADC1 ,ENABLE );
	RCC_ADCCLKConfig(RCC_PCLK2_Div6);//adc输入时钟不能超过14，选着6分频
	
	GPIO_InitTypeDef GPIO_InitStructure;
 	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AIN;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_4;
 	GPIO_Init(GPIOA, &GPIO_InitStructure);
	
	ADC_RegularChannelConfig(ADC1,ADC_Channel_4,1,ADC_SampleTime_55Cycles5);
	
	ADC_InitTypeDef ADC_InitStruct;
	ADC_InitStruct.ADC_ContinuousConvMode=DISABLE;
	ADC_InitStruct.ADC_DataAlign=ADC_DataAlign_Right;
	ADC_InitStruct.ADC_ExternalTrigConv= ADC_ExternalTrigConv_None ;//选者软件触发
	ADC_InitStruct.ADC_Mode=ADC_Mode_Independent;//选择独立模式，单个adc
	ADC_InitStruct.ADC_NbrOfChannel=1;
	ADC_InitStruct.ADC_ScanConvMode=DISABLE;
	
	ADC_Init(ADC1 ,& ADC_InitStruct);
	
	ADC_Cmd(ADC1,ENABLE);
	
	ADC_ResetCalibration(ADC1);
	while (ADC_GetResetCalibrationStatus(ADC1)==1);//
	
	ADC_StartCalibration(ADC1);
	while( ADC_GetCalibrationStatus(ADC1)==1);
}
uint16_t Get_ADC(void)
{
	ADC_SoftwareStartConvCmd(ADC1,ENABLE);//开始转换
	while(ADC_GetSoftwareStartConvStatus(ADC1)==1);
	return ADC_GetConversionValue(ADC1);
}
//获取瞬时电量
uint16_t GetBattery(void)
{	
	Battery_Value=3.3*Get_ADC()*4/4096*100-300;
	return Battery_Value;
}
//获取平均电量，读取100次进行平均

void GetCur_Power(void)
{
	while(Battery_num<100)
	{
		temp1+=GetBattery();
		Battery_num++;
	}
	
	CurBattery=temp1/100;
	temp1=0;
	Battery_num=0;
}
