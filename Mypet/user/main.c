#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.h"
#include "PWM.h"
#include "Action.h"
#include "variable.h"
#include "Voice.h"
#include "AD.h"
#include "Face_Config.h"
#include "LED_Breathing.h"

int main(void)
{	
	Timer_Init();        // 舵机 PWM：50Hz，CCR 500~2500
	Voice_Init();
	OLED_Init();
	AD_Init();
	OLED_ShowImage(0,0,128,64,Face_eyes);//眼睛
	OLED_Update();
	while(1)
	{	
		Face_Config();
		PetAction_Perform();	
	}	
}
void TIM3_IRQHandler (void)//和舵机一样周期为20ms,每20ms进入一次中断检查电量
{
	if(TIM_GetITStatus(TIM3,TIM_IT_Update)==1)
	{
		GetCur_Power();
		LED_Breathing();
		TIM_ClearITPendingBit(TIM3,TIM_IT_Update);

	}
	
		
}

