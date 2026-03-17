#include "stm32f10x.h"

// 均衡通道定义
#define BALANCE_CHANNEL_0 GPIO_Pin_0
#define BALANCE_CHANNEL_1 GPIO_Pin_1
#define BALANCE_CHANNEL_2 GPIO_Pin_2

// 初始化被动均衡模块
void Balance_Init(void)
{
    // 开启GPIOB时钟
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
    
    // 初始化PB0-PB2为推挽输出，用于被动均衡控制
    GPIO_InitTypeDef GPIO_InitStructure;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_InitStructure.GPIO_Pin = BALANCE_CHANNEL_0 | BALANCE_CHANNEL_1 | BALANCE_CHANNEL_2;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOB, &GPIO_InitStructure);
    
    // 初始化为高电平（均衡关闭）
    GPIO_SetBits(GPIOB, BALANCE_CHANNEL_0 | BALANCE_CHANNEL_1 | BALANCE_CHANNEL_2);
}

// 开启指定通道的均衡
void Balance_Start(uint8_t channel)
{
    if (channel == 0)
    {
        GPIO_ResetBits(GPIOB, BALANCE_CHANNEL_0);
    }
    else if (channel == 1)
    {
        GPIO_ResetBits(GPIOB, BALANCE_CHANNEL_1);
    }
    else if (channel == 2)
    {
        GPIO_ResetBits(GPIOB, BALANCE_CHANNEL_2);
    }
}

// 关闭指定通道的均衡
void Balance_Stop(uint8_t channel)
{
    if (channel == 0)
    {
        GPIO_SetBits(GPIOB, BALANCE_CHANNEL_0);
    }
    else if (channel == 1)
    {
        GPIO_SetBits(GPIOB, BALANCE_CHANNEL_1);
    }
    else if (channel == 2)
    {
        GPIO_SetBits(GPIOB, BALANCE_CHANNEL_2);
    }
}

// 关闭所有通道的均衡
void Balance_StopAll(void)
{
    GPIO_SetBits(GPIOB, BALANCE_CHANNEL_0 | BALANCE_CHANNEL_1 | BALANCE_CHANNEL_2);
}

// 均衡控制函数（预留接口）
void Balance_Control(uint16_t cellVoltages[3], float SOC)
{
    // 预留均衡逻辑接口
    // 后续可根据电池电压差异、SOC等参数实现主动均衡策略
}

// 获取均衡状态
uint8_t Balance_GetStatus(uint8_t channel)
{
    if (channel == 0)
    {
        return GPIO_ReadOutputDataBit(GPIOB, BALANCE_CHANNEL_0) ? 0 : 1;
    }
    else if (channel == 1)
    {
        return GPIO_ReadOutputDataBit(GPIOB, BALANCE_CHANNEL_1) ? 0 : 1;
    }
    else if (channel == 2)
    {
        return GPIO_ReadOutputDataBit(GPIOB, BALANCE_CHANNEL_2) ? 0 : 1;
    }
    return 0;
}
