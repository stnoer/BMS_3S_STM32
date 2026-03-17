#ifndef __AD_H
#define __AD_H

extern uint16_t AD_Value[5];
extern uint16_t AD_Filtered[5];

void AD_Init(void);
void AD_Filter(void);
uint16_t AD_GetBatteryVoltage(uint8_t channel);
int16_t AD_GetCurrent(void);
int16_t AD_GetTemperature(void);

#endif
