#include "stm32f10x.h" // Device header
#include "Delay.h"
#include "OLED.h"
#include "AD.h"
#include "SOC.h"
#include "Alarm.h"
#include "Balance.h"
#include "UART.h"

int main(void)
{
	/*模块初始化*/
	OLED_Init();	// OLED初始化
	AD_Init();		// AD初始化
	SOC_Init();		// SOC初始化
	Alarm_Init();	// 报警初始化
	Balance_Init(); // 均衡初始化
	UART_Init();	// 串口初始化

	/*变量定义*/
	uint16_t cellVoltages[3];	// 3节电池电压，单位mV
	int16_t current;			// 电流，单位mA
	int16_t temperature;		// 温度，单位0.1℃
	float SOC;					// SOC值，单位%
	uint8_t errorFlags;			// 错误标志
	uint32_t lastPrintTime = 0; // 上次打印时间

	while (1)
	{
		/*数据采集与滤波*/
		AD_Filter(); // 数据滤波

		/*获取电池电压、电流和温度*/
		for (uint8_t i = 0; i < 3; i++)
		{
			cellVoltages[i] = AD_GetBatteryVoltage(i);
		}
		current = AD_GetCurrent();
		temperature = AD_GetTemperature();

		/*更新SOC值*/
		SOC_Update();
		SOC = SOC_GetValue();

		/*检测异常状态*/
		Alarm_CheckStatus(cellVoltages, temperature);
		errorFlags = Alarm_GetErrorFlags();

		/*更新OLED显示*/
		OLED_ShowBMSStatus(cellVoltages, current, temperature, SOC, errorFlags);

		/*串口调试输出，每1秒打印一次*/
		if ((uint32_t)TIM2->CNT - lastPrintTime >= 1000)
		{
			UART_PrintBMSInfo(cellVoltages, current, temperature, SOC, errorFlags);
			lastPrintTime = (uint32_t)TIM2->CNT;
		}

		/*被动均衡控制（预留接口）*/
		Balance_Control(cellVoltages, SOC);

		/*延时100ms，保持循环周期*/
		Delay_ms(100);
	}
}
