#include "stm32f10x.h"                  // Device header

void IC_Init(void)
{
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM3, ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);
	
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;//结构体
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_6;//GPIO_Pin_15;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA, &GPIO_InitStructure);
	
	TIM_InternalClockConfig(TIM3);
	
	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStructure;
	TIM_TimeBaseInitStructure.TIM_ClockDivision = TIM_CKD_DIV1;
	TIM_TimeBaseInitStructure.TIM_CounterMode = TIM_CounterMode_Up; 
	TIM_TimeBaseInitStructure.TIM_Period = 65536 - 1;//自动重装值
	TIM_TimeBaseInitStructure.TIM_Prescaler = 72 - 1;//预分配系数/T=自动重装值+1/（72MHz/预分配系数+1）（定时器时钟频率））
	TIM_TimeBaseInitStructure.TIM_RepetitionCounter = 0;
	TIM_TimeBaseInit(TIM3, &TIM_TimeBaseInitStructure);
	
	TIM_ICInitTypeDef TIM_ICInitStructure;
	TIM_ICInitStructure.TIM_Channel = TIM_Channel_1;
	TIM_ICInitStructure.TIM_ICFilter = 0xF;
	TIM_ICInitStructure.TIM_ICPolarity = TIM_ICPolarity_Rising;
	TIM_ICInitStructure.TIM_ICPrescaler = TIM_ICPSC_DIV1;
	TIM_ICInitStructure.TIM_ICSelection = TIM_ICSelection_DirectTI;
	TIM_ICInit(TIM3, &TIM_ICInitStructure);
	//TIMx_CH1-4。x代表不同定时器，定时器有四个输入通道。
	//滤波器，数越大滤波效果越好
	//上沿触发还是下沿，还有both（一个高电平或低电平周期，算占空比可以用）
	//每次触发都有效，不分频，选div1
	//选直连通道（选交叉通道要怎么搞：交叉通道已经在硬件层面规定了是下面一个（x+1））
	//那边输入已与之对应（选择G6通过映射可知说明是channel1），我们这样选择。
	TIM_SelectInputTrigger(TIM3, TIM_TS_TI1FP1);
	TIM_SelectSlaveMode(TIM3, TIM_SlaveMode_Reset);
	//从模式配置，TI1FP1来了直接把定时器复位ccr清零。
	//TI1FP1来了又要读取又要复位，那我怎么保证先读取完在复位，反了就读不到了。
	//难道主模式更快？
	TIM_Cmd(TIM3, ENABLE);
}

uint32_t IC_GetFreq(void)
{
	return 1000000 / (TIM_GetCapture1(TIM3)+1);
}	//getcapture是返回ccr的值
