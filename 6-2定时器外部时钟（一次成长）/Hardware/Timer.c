#include "stm32f10x.h"                  // Device header

uint16_t num;
uint16_t num0;
void Timer_Init(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2, ENABLE);
	//打开io和TIM的总线上的时钟：1.查找设备所连接的总线（STM32F10xxx参考手册-系统结构）
	//时钟配置参考手册“时钟树”，该处为使能函数。
	//（不主动配置则选择默认为内部RC振荡时钟8MHz，随后借此启动PLLSRC，
	//经过锁相环倍频为72MHz，稳定后将其作为系统时钟72MHz。
	//分配给外设可能还要分频总线（不设置默认不分频），如“APB1预分频器”）
	//默认设置在startup_stm32f10x.h中的SystemInit函数。
	
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode =  GPIO_Mode_IN_FLOATING;//结构体
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_9;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOB, &GPIO_InitStructure);
	//io口配置
	
	TIM_ETRClockMode2Config(TIM2, TIM_ExtTRGPSC_OFF, TIM_ExtTRGPolarity_NonInverted, 0x04);
	//设置外部时钟为时钟源
	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStructure;
	TIM_TimeBaseInitStructure.TIM_ClockDivision = TIM_CKD_DIV1;//滤波频率
	TIM_TimeBaseInitStructure.TIM_CounterMode = TIM_CounterMode_Up; 
	TIM_TimeBaseInitStructure.TIM_Period = 10 - 1;
	TIM_TimeBaseInitStructure.TIM_Prescaler = 1 - 1;
	TIM_TimeBaseInitStructure.TIM_RepetitionCounter = 0;
	TIM_TimeBaseInit(TIM2, &TIM_TimeBaseInitStructure);
	//配置时基单元。预分频、自动重装、时钟频率对计数、触发频率的影响
	//3.计数模式向上、下、中央
	//倒数第二行：重复计数器（高级定时器特有），相当于联级、再分频。
	TIM_ICInitTypeDef  TIM_ICInitStructure;
	TIM_ICInitStructure.TIM_Channel = TIM_Channel_4;
	TIM_ICInitStructure.TIM_ICPolarity = TIM_ICPolarity_Rising;
	TIM_ICInitStructure.TIM_ICSelection = TIM_ICSelection_DirectTI;
	//TIM_ICInitStructure.TIM_ICPrescaler = TIM_ICPrescaler_DIV1;
	TIM_ICInitStructure.TIM_ICFilter = 0x0;
	TIM_ICInit(TIM2, &TIM_ICInitStructure);
	//IC行为输入捕获内容。
	TIM_ClearFlag(TIM2, TIM_FLAG_Update);
	//中断初始化后标志位会为中断状态，等待配置完后会立马进入一次中断，
	//只需要提前将标志位更改即可
	TIM_ITConfig(TIM2, TIM_IT_Update, ENABLE);
	//中断控制，配置给TIM2（自动重装溢出触发）
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
	
	NVIC_InitTypeDef NVIC_InitStructure;
	NVIC_InitStructure.NVIC_IRQChannel = TIM2_IRQn;
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 2;
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1;
	NVIC_Init(&NVIC_InitStructure);
	//优先级配置
	TIM_Cmd(TIM2, ENABLE);//使能TIM2非时钟电路
}

uint16_t Timer_GetCounter(void)
{
	return TIM_GetCounter(TIM2);
}


void TIM2_IRQHandler(void)
{
	if (TIM_GetITStatus(TIM2, TIM_IT_Update) == SET)//标志位判断
	{
		num0 = 0;
		num ++;
		TIM_ClearITPendingBit(TIM2,TIM_IT_Update);
	}
}
