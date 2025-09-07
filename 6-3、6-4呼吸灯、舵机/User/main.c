#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.h"
#include "PWM.h"

uint8_t i;

int main(void)
{
	PWM_Init();
	PWM_SetCompare2(1500);
	while(1)
	{
		//for(i)呼吸灯
	}
}


