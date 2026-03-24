#include "Rocker.h"
uint16_t volatile ADC_Buffer[2];
extern ADC_HandleTypeDef hadc1;
void Rocker_Init(void){
    HAL_ADC_Start_DMA(&hadc1, (uint32_t*)ADC_Buffer, 2);
}
uint8_t Rocker_Y(){
    if(ADC_Buffer[0] < 1000){
        return 1;
    }else if(ADC_Buffer[0] > 3000){
        return 2;
    }else{
        return 0;
    }
}