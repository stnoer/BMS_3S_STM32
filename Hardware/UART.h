#ifndef __UART_H
#define __UART_H

void UART_Init(void);
void UART_SendByte(uint8_t byte);
void UART_SendString(char *string);
void UART_SendNum(uint32_t num, uint8_t length);
void UART_SendFloat(float num, uint8_t integer, uint8_t decimal);
void UART_PrintBMSInfo(uint16_t cellVoltages[3], int16_t current, int16_t temperature, float SOC, uint8_t errorFlags);

#endif
