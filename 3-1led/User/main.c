#include "stm32f10x.h"                  // Device header
#include "Delay.h"

int main(void)
{
	/*RCC->APB2ENR = 0x00000010;
	GPIOC->CRH = 0x00300000;
	GPIOC->ODR = 0x00000000;*/
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);//时钟配置，相当于打开总电源及其频率
	
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode =  GPIO_Mode_Out_PP;//结构体
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	
	GPIO_Init(GPIOA, &GPIO_InitStructure);//传参取值
//	GPIO_SetBits(GPIOC, GPIO_Pin_13);//高电平
//	GPIO_ResetBits(GPIOC, GPIO_Pin_13);//低电平
	int i = 0;
	while(i<=100)
	{
		GPIO_WriteBit(GPIOA, GPIO_Pin_0,Bit_RESET);
		Delay_ms(1000);
		GPIO_WriteBit(GPIOA, GPIO_Pin_0,Bit_SET);
		Delay_ms(1000);
		i++;
	}
}
