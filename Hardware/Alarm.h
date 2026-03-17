#ifndef __ALARM_H
#define __ALARM_H

void Alarm_Init(void);
void Alarm_CheckStatus(uint16_t cellVoltages[3], int16_t temperature);
uint8_t Alarm_GetErrorFlags(void);
uint8_t Alarm_IsActive(void);
void Alarm_Trigger(void);
void Alarm_Stop(void);

#endif
