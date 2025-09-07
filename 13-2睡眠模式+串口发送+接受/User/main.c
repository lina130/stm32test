#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.h"
#include "Serial.h"
#include <stdio.h>

uint8_t RxData;

int main(void)
{
	OLED_Init();
	
	Serial_Init();
	
	//Serial_SendByte(0x41);
	
	//uint8_t MyArray[] = {0x44, 0x45};
	//Serial_SendArray(MyArray, 2);
	
	//Serial_SendString("HelloWorld\r\n");
	
	//Serial_SendNumber(12345, 5);
	//printf("Num=%d\r\n", 666);
	OLED_ShowString(1, 1, "RxData:");
	
	while(1)
	{
		if (Serial_GetRxFlag() == 1)
		{
			RxData = Serial_GetRxData();	
			Serial_SendByte(RxData);
			OLED_ShowHexNum(1, 8, RxData, 2);
		}
		
		OLED_ShowString(2, 1, "Running");
		Delay_ms(100);
		OLED_ShowString(2, 1, "       ");
		Delay_ms(100);
		
		__WFI();
	}
}


