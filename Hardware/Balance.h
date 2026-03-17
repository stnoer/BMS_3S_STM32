#ifndef __BALANCE_H
#define __BALANCE_H

void Balance_Init(void);
void Balance_Start(uint8_t channel);
void Balance_Stop(uint8_t channel);
void Balance_StopAll(void);
void Balance_Control(uint16_t cellVoltages[3], float SOC);
uint8_t Balance_GetStatus(uint8_t channel);

#endif
