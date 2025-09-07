#ifndef __SERIAL_H
#define __SERIAL_H

void Serial_SendByte(uint8_t Byte);
void Serial_Init();
void Serial_SendArray(uint8_t *Array, uint16_t Length);
void Serial_SendString(char *String);
void Serial_SendNumber(uint32_t Number, uint8_t Length);
void USART1_IRQHandler(void);

uint8_t Serial_GetRxFlag(void);
void Serial_SendPacket(void);
extern char Serial_RxPacket[100];
extern uint8_t Serial_RxFlag;

#endif
