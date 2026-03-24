#ifndef __TIM_H
#define __TIM_H
#include "main.h"
extern TIM_HandleTypeDef htim3;
extern TIM_HandleTypeDef htim4;
void TIM3_Init(void);
void TIM4_Init(void);
void TIM4_Stop(void);
#endif /* __TIM_H */