#include "main.h"
void WKUP_Init(void)
{
    __HAL_PWR_CLEAR_FLAG(PWR_FLAG_SB);
}

void Enter_Standby(void)
{
    __HAL_PWR_CLEAR_FLAG(PWR_FLAG_WU);
    HAL_PWR_EnableWakeUpPin(PWR_WAKEUP_PIN1);
    HAL_PWR_EnterSTANDBYMode();
}