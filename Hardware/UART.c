#include "stm32f10x.h"

// 串口初始化
void UART_Init(void)
{
    // 开启USART1时钟
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_USART1 | RCC_APB2Periph_GPIOA, ENABLE);
    
    // 初始化GPIO
    GPIO_InitTypeDef GPIO_InitStructure;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_9;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOA, &GPIO_InitStructure);
    
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_10;
    GPIO_Init(GPIOA, &GPIO_InitStructure);
    
    // 初始化USART1
    USART_InitTypeDef USART_InitStructure;
    USART_InitStructure.USART_BaudRate = 115200;
    USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
    USART_InitStructure.USART_Mode = USART_Mode_Tx | USART_Mode_Rx;
    USART_InitStructure.USART_Parity = USART_Parity_No;
    USART_InitStructure.USART_StopBits = USART_StopBits_1;
    USART_InitStructure.USART_WordLength = USART_WordLength_8b;
    USART_Init(USART1, &USART_InitStructure);
    
    // 使能USART1
    USART_Cmd(USART1, ENABLE);
}

// 串口发送一个字节
void UART_SendByte(uint8_t byte)
{
    while (USART_GetFlagStatus(USART1, USART_FLAG_TC) == RESET);
    USART_SendData(USART1, byte);
}

// 串口发送字符串
void UART_SendString(char *string)
{
    while (*string != '\0')
    {
        UART_SendByte(*string);
        string++;
    }
}

// 串口发送数字
void UART_SendNum(uint32_t num, uint8_t length)
{
    uint8_t i;
    for (i = 0; i < length; i++)
    {
        UART_SendByte(num / (10 * length - i - 1) % 10 + '0');
    }
}

// 串口发送浮点数
void UART_SendFloat(float num, uint8_t integer, uint8_t decimal)
{
    uint32_t intPart;
    uint32_t decPart;
    
    // 处理负数
    if (num < 0)
    {
        UART_SendByte('-');
        num = -num;
    }
    else
    {
        UART_SendByte('+');
    }
    
    // 提取整数部分
    intPart = (uint32_t)num;
    
    // 提取小数部分
    decPart = (uint32_t)((num - intPart) * 10 * decimal);
    
    // 发送整数部分
    UART_SendNum(intPart, integer);
    
    // 发送小数点
    UART_SendByte('.');
    
    // 发送小数部分
    UART_SendNum(decPart, decimal);
}

// 打印BMS调试信息
void UART_PrintBMSInfo(uint16_t cellVoltages[3], int16_t current, int16_t temperature, float SOC, uint8_t errorFlags)
{
    // 发送电池电压
    UART_SendString("Cell Voltages: ");
    for (uint8_t i = 0; i < 3; i++)
    {
        UART_SendFloat(cellVoltages[i] / 1000.0f, 1, 3);
        UART_SendString("V ");
    }
    UART_SendString("\r\n");
    
    // 发送电流
    UART_SendString("Current: ");
    UART_SendFloat(current / 1000.0f, 1, 3);
    UART_SendString("A\r\n");
    
    // 发送温度
    UART_SendString("Temperature: ");
    UART_SendFloat(temperature / 10.0f, 2, 1);
    UART_SendString("C\r\n");
    
    // 发送SOC
    UART_SendString("SOC: ");
    UART_SendFloat(SOC, 3, 1);
    UART_SendString("%\r\n");
    
    // 发送错误标志
    UART_SendString("Error Flags: ");
    if (errorFlags & 0x01) UART_SendString("OverCharge ");
    if (errorFlags & 0x02) UART_SendString("UnderVoltage ");
    if (errorFlags & 0x04) UART_SendString("OverTemperature ");
    if (errorFlags & 0x08) UART_SendString("LowTemperature ");
    if (errorFlags == 0) UART_SendString("None");
    UART_SendString("\r\n\r\n");
}
