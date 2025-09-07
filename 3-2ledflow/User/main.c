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
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_All;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	
	GPIO_Init(GPIOA, &GPIO_InitStructure);//传参取值
//	GPIO_SetBits(GPIOC, GPIO_Pin_13);//高电平
//	GPIO_ResetBits(GPIOC, GPIO_Pin_13);//低电平
	/*while(1)
	{
		GPIO_Write(GPIOA, ~0x0001);//0000 0000 0000 0001
		Delay_ms(150);
		GPIO_Write(GPIOA, ~0x0002);
		Delay_ms(150);
		GPIO_Write(GPIOA, ~0x0004);
		Delay_ms(150);
		GPIO_Write(GPIOA, ~0x0008);
		Delay_ms(150);
		GPIO_Write(GPIOA, ~0x0010);
		Delay_ms(150);
	}*/
	
	int num = 0x0001;
	while(1){
	num = 0x0001;
	for(int i = 0;i<5;i++){
		int j = 0;
		num = 0x0001;
		while(j<i){
			num = num*2;
			j++;
		}
		GPIO_Write(GPIOA, ~(num));
		Delay_ms(100);
	}
	/*for(int j=0;j<8;j++) {
		GPIO_Write(GPIOA,~(0x0001<<j)); Delay_ms(100);
	}*/
	}
}



