#include "stm32f10x.h"                  // Device header
void Timer_Init(void)
{
	RCC_APB1PeriphClockCmd (RCC_APB1Periph_TIM2|RCC_APB1Periph_TIM3,ENABLE);
	RCC_APB2PeriphClockCmd (RCC_APB2Periph_GPIOA,ENABLE);
	RCC_APB2PeriphClockCmd (RCC_APB2Periph_GPIOB,ENABLE);

	GPIO_InitTypeDef GPIO_InitStructure;
 	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0|GPIO_Pin_1|GPIO_Pin_2|GPIO_Pin_3|GPIO_Pin_6;
 	GPIO_Init(GPIOA, &GPIO_InitStructure);

 	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0|GPIO_Pin_1;
 	GPIO_Init(GPIOB, &GPIO_InitStructure);

	TIM_InternalClockConfig(TIM2);
	TIM_InternalClockConfig(TIM3);//开启内部时钟
	
	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStruct;
	TIM_TimeBaseInitStruct.TIM_ClockDivision=TIM_CKD_DIV1;
	TIM_TimeBaseInitStruct.TIM_CounterMode=TIM_CounterMode_Up;
	TIM_TimeBaseInitStruct.TIM_Period=20000-1;
	TIM_TimeBaseInitStruct.TIM_Prescaler=72-1;
	TIM_TimeBaseInitStruct.TIM_RepetitionCounter=0;
	TIM_TimeBaseInit(TIM2,&TIM_TimeBaseInitStruct);
	TIM_TimeBaseInit(TIM3,&TIM_TimeBaseInitStruct);
	
	NVIC_InitTypeDef NVIC_InitStructure;
	NVIC_InitStructure.NVIC_IRQChannel=TIM3_IRQn;
	NVIC_InitStructure.NVIC_IRQChannelCmd=ENABLE;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority=0;
	NVIC_InitStructure.NVIC_IRQChannelSubPriority=0;
	NVIC_Init(&NVIC_InitStructure);
	TIM_ITConfig(TIM3,TIM_IT_Update,ENABLE);

	TIM_OCInitTypeDef TIM_OCInitStruct;
	TIM_OCInitStruct.TIM_OCMode=TIM_OCMode_PWM1;
	TIM_OCInitStruct.TIM_OCPolarity=TIM_OCPolarity_High;
	TIM_OCInitStruct.TIM_OutputState=ENABLE;
	TIM_OCInitStruct.TIM_Pulse=1500;//ccR，上电先回中位，防止舵机堵转
	TIM_OC1Init(TIM2, &TIM_OCInitStruct);
	TIM_OC2Init(TIM2, &TIM_OCInitStruct);
	TIM_OC3Init(TIM2, &TIM_OCInitStruct);
	TIM_OC4Init(TIM2, &TIM_OCInitStruct);

	TIM_OC1Init(TIM3, &TIM_OCInitStruct);
	TIM_OC3Init(TIM3, &TIM_OCInitStruct);
	TIM_OC4Init(TIM3, &TIM_OCInitStruct);

	TIM_Cmd(TIM2 ,ENABLE);	
	TIM_Cmd(TIM3 ,ENABLE);	
}



//设置腿的占空比
void PWM_SetCompare1(uint16_t Compare)
{
	TIM2->CCR1=Compare;
}

void PWM_SetCompare2(uint16_t Compare)
{
	TIM2->CCR2=Compare;
}

void PWM_SetCompare3(uint16_t Compare)
{
	TIM2->CCR3=Compare;
}

void PWM_SetCompare4(uint16_t Compare)
{
	TIM2->CCR4=Compare;
}
//尾巴占空比
void PWM_SetCompare5(uint16_t Compare)
{
	TIM3->CCR1=Compare;
}



//狗腿子角度设置
void Servo_angle1(float angle)//左上
{
	uint16_t Compare;
	Compare=angle/180.0f*2000.0f+500;
	PWM_SetCompare1(Compare);
}
void Servo_angle2(float angle)//右上
{
	uint16_t Compare;
	Compare=(180-angle)/180.0f*2000.0f+500;
	PWM_SetCompare2(Compare);
}
void Servo_angle3(float angle)//左下
{
	uint16_t Compare;
	Compare=angle/180.0f*2000.0f+500;
	PWM_SetCompare3(Compare);
}
void Servo_angle4(float angle)//右下
{
	uint16_t Compare;
	Compare=(180-angle)/180.0f*2000.0f+500;
	PWM_SetCompare4(Compare);
}
//狗尾巴角度
void Servo_angle5(float angle)//PA6
{
	uint16_t Compare;
	Compare=angle/180.0f*2000.0f+500;
	PWM_SetCompare5(Compare);
}

void PWM_LED1(uint16_t Compare)//PA0
{
	TIM3->CCR3=Compare;
}
void PWM_LED2(uint16_t Compare)//PA6
{
	TIM3->CCR4=Compare;
}

