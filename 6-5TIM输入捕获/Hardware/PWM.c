#include "stm32f10x.h"                  // Device header

void PWM_Init(void)
{
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2, ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);
	
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode =  GPIO_Mode_AF_PP;//结构体
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0;//GPIO_Pin_15;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA, &GPIO_InitStructure);
	
	TIM_InternalClockConfig(TIM2);
	
	
	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStructure;
	TIM_TimeBaseInitStructure.TIM_ClockDivision = TIM_CKD_DIV1;
	TIM_TimeBaseInitStructure.TIM_CounterMode = TIM_CounterMode_Up; 
	TIM_TimeBaseInitStructure.TIM_Period = 100 - 1;//自动重装值
	TIM_TimeBaseInitStructure.TIM_Prescaler = 720 - 1;//预分配系数													//T=自动重装值+1/（72MHz/预分配系数+1）（定时器时钟频率））
	TIM_TimeBaseInitStructure.TIM_RepetitionCounter = 0;
	TIM_TimeBaseInit(TIM2, &TIM_TimeBaseInitStructure);
	
	TIM_OCInitTypeDef TIM_OCInitStructrue;
	TIM_OCStructInit(&TIM_OCInitStructrue);
	
	TIM_OCInitStructrue.TIM_OCMode = TIM_OCMode_PWM1;
	TIM_OCInitStructrue.TIM_OCPolarity = TIM_OCPolarity_High;
	TIM_OCInitStructrue.TIM_OutputState = TIM_OutputState_Enable;
	TIM_OCInitStructrue.TIM_Pulse = 0;//CCR
	TIM_OC1Init(TIM2, &TIM_OCInitStructrue);
	
	TIM_Cmd(TIM2, ENABLE);
}

void PWM_SetCompare1(uint16_t Compare)
{
	TIM_SetCompare1(TIM2,Compare);
}//调节ccr1的值控制占空比

void PWM_SetPrescaler(uint16_t Prescaler)
{
	TIM_PrescalerConfig(TIM2, Prescaler, TIM_PSCReloadMode_Immediate);
}//immediate修改直接生效，会导致该触发周期内计数周期不统一，但是没关系无所谓没影响
//Update重装之后生效（下一个周期）
