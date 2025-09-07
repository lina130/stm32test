#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.h"
#include "AD.h"

uint16_t ADValue;
uint16_t AD1;
uint16_t AD2;
uint16_t max = 10000;
float Voltage;
	
int main(void)
{
	OLED_Init();
	AD_Init();
	
	OLED_ShowString(1,1, "ADValue:");
	OLED_ShowString(2,1, "Voltage:0.00V");
	OLED_ShowString(3,1, "AD1:");
	OLED_ShowString(4,1, "AD2:");
	OLED_ShowString(3,10, "MAX:");
	
	while(1)
	{
		AD1 = AD_GetValue(ADC_Channel_1);
		AD2 = AD_GetValue(ADC_Channel_2);
		
		ADValue = AD_GetValue(ADC_Channel_0);
		Voltage = (float)ADValue / 4095 * 3.3;
		
		OLED_ShowNum(1, 9,ADValue, 4);
		OLED_ShowNum(2, 9, Voltage, 1);
		OLED_ShowNum(2, 11, (uint16_t)(Voltage*100)%100, 2);
		OLED_ShowNum(3, 5,AD1, 4);
		OLED_ShowNum(4, 5,AD2, 4);
		if(max>AD1)
		{
			max = AD1;
		}
		OLED_ShowNum(4, 10,max, 4);
		Delay_ms(100);
	}
}


