#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "LED.h"
#include "Timer.h"

extern uint16_t num0;
extern uint16_t num;

int main(void)
{
	Timer_Init();
	LED_Init();
	
	while(1)
	{
		//num = sensorcount_Get0();
		//num = Encoder_Get();
		if(num %2 != 0)
		{
			num0 |= 0x0001;
		}
		if(num %4/2 != 0)
		{ 
			num0 |= 0x0002;
		}
		if(num %8/4 != 0)
		{
			num0 |= 0x0004;
		}
		if(num %16/8 != 0)
		{
			num0 |= 0x0008;
		}
		if(num %32/16 != 0)
		{
			num0 |= 0x0010;
		}
		if(num % 64/32 != 0)
		{
			num0 |= 0x0020;
		}
		GPIO_Write(GPIOA, ~(num0));
	}

}


