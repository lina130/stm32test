#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "LED.h"
#include "Key.h"
#include "Sensor.h"
#include "encoder.h"
uint8_t KeyNum;
int main(void)
{
	uint16_t num;
	LED_Init();
	Sensor_Init();
	Encoder_Init1();
	while(1)
	{
		//num = sensorcount_Get0();
		num = Encoder_Get();
		if(sensorcount_Get()%2 != 0)
		{
			num |= 0x0001;
		}
		if(sensorcount_Get()%4/2 != 0)
		{
			num |= 0x0002;
		}
		if(sensorcount_Get()%8/4 != 0)
		{
			num |= 0x0004;
		}
		if(sensorcount_Get()%16/8 != 0)
		{
			num |= 0x0008;
		}
		if(sensorcount_Get()%32/16 != 0)
		{
			num |= 0x0010;
		}
		if(sensorcount_Get()%64/32 != 0)
		{
			num |= 0x0020;
		}
		GPIO_Write(GPIOA, ~(num));
	}

}


