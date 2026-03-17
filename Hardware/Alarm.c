#include "stm32f10x.h"

// 保护阈值定义
#define OVER_CHARGE_VOLTAGE 4200  // 过充阈值，单位mV
#define UNDER_VOLTAGE 2500       // 欠压阈值，单位mV
#define OVER_TEMPERATURE 600      // 过温阈值，单位0.1℃
#define LOW_TEMPERATURE 0         // 低温阈值，单位0.1℃

// 恢复阈值定义
#define RECOVER_CHARGE_VOLTAGE 4100  // 过充恢复阈值，单位mV
#define RECOVER_DISCHARGE_VOLTAGE 2700  // 欠压恢复阈值，单位mV
#define RECOVER_TEMPERATURE 550     // 过温恢复阈值，单位0.1℃
#define RECOVER_LOW_TEMPERATURE 50  // 低温恢复阈值，单位0.1℃

// 错误标志位定义
typedef struct {
    uint8_t overCharge : 1;    // 过充标志
    uint8_t underVoltage : 1;  // 欠压标志
    uint8_t overTemperature : 1;  // 过温标志
    uint8_t lowTemperature : 1;   // 低温标志
    uint8_t alarmActive : 1;    // 报警激活标志
} ErrorFlags;

static ErrorFlags errorFlags = {0};

// 初始化报警模块
void Alarm_Init(void)
{
    // 开启GPIOB时钟
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
    
    // 初始化PB10为推挽输出，用于声光报警
    GPIO_InitTypeDef GPIO_InitStructure;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_10;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOB, &GPIO_InitStructure);
    
    // 初始化为高电平（报警关闭）
    GPIO_SetBits(GPIOB, GPIO_Pin_10);
}

// 检测异常状态
void Alarm_CheckStatus(uint16_t cellVoltages[3], int16_t temperature)
{
    uint8_t i;
    uint8_t newAlarm = 0;
    
    // 检查过充
    for (i = 0; i < 3; i++)
    {
        if (cellVoltages[i] >= OVER_CHARGE_VOLTAGE)
        {
            errorFlags.overCharge = 1;
            newAlarm = 1;
        }
        else if (cellVoltages[i] < RECOVER_CHARGE_VOLTAGE)
        {
            errorFlags.overCharge = 0;
        }
    }
    
    // 检查欠压
    for (i = 0; i < 3; i++)
    {
        if (cellVoltages[i] <= UNDER_VOLTAGE)
        {
            errorFlags.underVoltage = 1;
            newAlarm = 1;
        }
        else if (cellVoltages[i] > RECOVER_DISCHARGE_VOLTAGE)
        {
            errorFlags.underVoltage = 0;
        }
    }
    
    // 检查过温
    if (temperature >= OVER_TEMPERATURE)
    {
        errorFlags.overTemperature = 1;
        newAlarm = 1;
    }
    else if (temperature < RECOVER_TEMPERATURE)
    {
        errorFlags.overTemperature = 0;
    }
    
    // 检查低温
    if (temperature <= LOW_TEMPERATURE)
    {
        errorFlags.lowTemperature = 1;
        newAlarm = 1;
    }
    else if (temperature > RECOVER_LOW_TEMPERATURE)
    {
        errorFlags.lowTemperature = 0;
    }
    
    // 更新报警状态
    if (newAlarm)
    {
        errorFlags.alarmActive = 1;
        GPIO_ResetBits(GPIOB, GPIO_Pin_10);  // 拉低PB10，触发报警
    }
    else
    {
        errorFlags.alarmActive = 0;
        GPIO_SetBits(GPIOB, GPIO_Pin_10);  // 拉高PB10，关闭报警
    }
}

// 获取错误标志
uint8_t Alarm_GetErrorFlags(void)
{
    uint8_t flags = 0;
    
    if (errorFlags.overCharge)
        flags |= 0x01;
    if (errorFlags.underVoltage)
        flags |= 0x02;
    if (errorFlags.overTemperature)
        flags |= 0x04;
    if (errorFlags.lowTemperature)
        flags |= 0x08;
    
    return flags;
}

// 获取报警激活状态
uint8_t Alarm_IsActive(void)
{
    return errorFlags.alarmActive;
}

// 手动触发报警
void Alarm_Trigger(void)
{
    errorFlags.alarmActive = 1;
    GPIO_ResetBits(GPIOB, GPIO_Pin_10);
}

// 手动关闭报警
void Alarm_Stop(void)
{
    errorFlags.alarmActive = 0;
    GPIO_SetBits(GPIOB, GPIO_Pin_10);
}
