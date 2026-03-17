#include "stm32f10x.h"
#include "AD.h"
#include <stm32f10x_rcc.h>
#include <stm32f10x_tim.h>
#include <math.h>

#define BATTERY_CAPACITY 2200 // 电池容量，单位mAh
// 国标GB/T 36276-2018规定的常温区间（0℃~45℃）基准库仑效率
#define DEFAULT_EFFICIENCY 0.95f

// 国标参考的温度阈值定义
#define TEMP_LOW_THRESHOLD 0.0f   // 低温阈值（℃）
#define TEMP_HIGH_THRESHOLD 45.0f // 高温阈值（℃）
#define TEMP_LOW_LIMIT -20.0f     // 国标测试最低温度（℃）
#define TEMP_HIGH_LIMIT 60.0f     // 国标测试最高温度（℃）

static float SOC = 100.0f;          // 初始SOC值，100%
static uint32_t lastUpdateTime = 0; // 上次更新时间

/**
 * @brief  根据温度获取锂电池充放电库仑效率（基于国标GB/T 36276-2018）
 * @param  temperature: 温度值（单位：0.1℃，如250表示25.0℃）
 * @retval 库仑效率值（0~1），用于SOC安时积分法的温度补偿
 * @note   1. 国标要求：测试温度范围-20℃~60℃，常温区间0℃~45℃效率≥95%
 *         2. 低温（<0℃）：效率随温度降低线性衰减，-20℃时最低80%（国标下限）
 *         3. 高温（>45℃）：效率随温度升高线性衰减，60℃时最低88%（国标下限）
 */
float SOC_GetEfficiency(int16_t temperature)
{
    // 转换为实际温度（℃），输入值为0.1℃精度（如传感器采集的原始值）
    float temp = temperature / 10.0f;
    float efficiency = DEFAULT_EFFICIENCY;

    // 1. 温度越限保护（符合国标测试范围，避免异常值）
    if (temp < TEMP_LOW_LIMIT)
        temp = TEMP_LOW_LIMIT;
    if (temp > TEMP_HIGH_LIMIT)
        temp = TEMP_HIGH_LIMIT;

    // 2. 低温区间（<0℃）：按国标线性衰减（0℃=95%，-20℃=80%）
    if (temp < TEMP_LOW_THRESHOLD)
    {
        // 线性插值公式：效率 = 95% - (0.75% × 低于0℃的温度绝对值)
        // 推导自国标：-20℃效率80%，则每降1℃效率降低(95-80)/20=0.75%
        efficiency = 0.95f - (0.0075f * fabs(temp));
    }
    // 3. 高温区间（>45℃）：按国标线性衰减（45℃=95%，60℃=88%）
    else if (temp > TEMP_HIGH_THRESHOLD)
    {
        // 线性插值公式：效率 = 95% - (0.4667% × 高于45℃的温度值)
        // 推导自国标：60℃效率88%，则每升1℃效率降低(95-88)/15≈0.4667%
        efficiency = 0.95f - (0.004667f * (temp - TEMP_HIGH_THRESHOLD));
    }

    // 4. 效率值下限保护（避免极端计算值）
    if (efficiency < 0.80f)
        efficiency = 0.80f;

    return efficiency;
}

// 更新SOC值
void SOC_Update(void)
{
    static uint32_t currentTime = 0;
    uint32_t deltaTime;  // 时间间隔，单位ms
    int16_t current;     // 电流，单位mA
    int16_t temperature; // 温度，单位0.1℃
    float efficiency;    // 充放电效率
    float deltaSOC;      // SOC变化量

    // 获取当前时间
    currentTime = (uint32_t)TIM2->CNT; // 假设使用TIM2作为系统时钟，需要在主程序中初始化

    // 计算时间间隔
    if (currentTime >= lastUpdateTime)
    {
        deltaTime = currentTime - lastUpdateTime;
    }
    else
    {
        deltaTime = 0xFFFFFFFF - lastUpdateTime + currentTime + 1;
    }

    // 获取电流和温度
    current = AD_GetCurrent();
    temperature = AD_GetTemperature();

    // 获取效率
    efficiency = SOC_GetEfficiency(temperature);

    // 计算SOC变化量
    // 放电时电流为负，SOC递减；充电时电流为正，SOC递增
    deltaSOC = (float)current * deltaTime / (3600000.0f * BATTERY_CAPACITY) * 100.0f * efficiency;

    // 更新SOC值
    SOC += deltaSOC;

    // SOC边界限制
    if (SOC > 100.0f)
    {
        SOC = 100.0f;
    }
    else if (SOC < 0.0f)
    {
        SOC = 0.0f;
    }

    // 更新上次时间
    lastUpdateTime = currentTime;
}

// 获取当前SOC值
float SOC_GetValue(void)
{
    return SOC;
}

// 设置初始SOC值
void SOC_SetValue(float value)
{
    if (value >= 0.0f && value <= 100.0f)
    {
        SOC = value;
    }
}

// SOC模块初始化
void SOC_Init(void)
{
    // 初始化TIM2用于计时
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2, ENABLE);

    TIM_TimeBaseInitTypeDef TIM_TimeBaseStructure;
    TIM_TimeBaseStructure.TIM_Period = 0xFFFF;
    TIM_TimeBaseStructure.TIM_Prescaler = 71;
    TIM_TimeBaseStructure.TIM_ClockDivision = TIM_CKD_DIV1;
    TIM_TimeBaseStructure.TIM_CounterMode = TIM_CounterMode_Up;
    TIM_TimeBaseInit(TIM2, &TIM_TimeBaseStructure);

    TIM_Cmd(TIM2, ENABLE);

    // 初始化SOC值和时间
    SOC = 100.0f;
    lastUpdateTime = (uint32_t)TIM2->CNT;
}
