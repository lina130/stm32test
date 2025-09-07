#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "light.h"
#include "LightSensor.h"

int main(void)
{
	light_Init();
	LightSensor_Init();
	
	while(1)
	{
		if(LightSensor_Get() == 1)
		{
			light_ON();
		}
		else
		{
			light_OFF();
		}
	}
}


