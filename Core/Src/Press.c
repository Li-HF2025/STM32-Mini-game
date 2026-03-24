#include "main.h"
uint8_t volatile pressFlag;
void Press_Init(){
    HAL_NVIC_SetPriority(EXTI15_10_IRQn, 1, 1);
    HAL_NVIC_ClearPendingIRQ(EXTI15_10_IRQn);
}
void Press_Enable(){
    pressFlag = 0;
    __HAL_GPIO_EXTI_CLEAR_IT(Press_Pin);
    HAL_NVIC_EnableIRQ(EXTI15_10_IRQn);
}
void Press_Disable(){
    __HAL_GPIO_EXTI_CLEAR_IT(Press_Pin);
    HAL_NVIC_DisableIRQ(EXTI15_10_IRQn);
    pressFlag = 0;
}
uint8_t pressCheck(){
    if(pressFlag == 1){
        pressFlag = 0;
        return 1;
    }
    return 0;
}