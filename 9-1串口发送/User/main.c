#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.h"
#include "Serial.h"
#include <stdio.h>

int main(void)
{
	OLED_Init();
	
	Serial_Init();
	
	//Serial_SendByte(0x41);
	
	//uint8_t MyArray[] = {0x44, 0x45};
	//Serial_SendArray(MyArray, 2);
	
	//Serial_SendString("HelloWorld\r\n");
	
	//Serial_SendNumber(12345, 5);
	printf("Num=%d\r\n", 666);//重定向到串口
	char String[100];
	sprintf(String, "Num=%d\r\n", 666);//重定向
	Serial_SendString(String);
	
	while(1)
	{
	
	}
}


