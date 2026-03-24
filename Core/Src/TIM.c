#include "TIM.h"
#include "OLED.h"

extern uint16_t ADC_Buffer[2];
extern int8_t speedX;
extern int8_t speedY;
extern uint8_t posX;
extern uint8_t posY;

void TIM3_Init(void)
{
    HAL_TIM_Base_Start_IT(&htim3);
}
void TIM4_Init(void)
{
    HAL_TIM_Base_Start_IT(&htim4);
}
void TIM4_Stop(void)
{
    HAL_TIM_Base_Stop_IT(&htim4);
}
// void TIM3_IRQHandler(void)
// {
//     if (__HAL_TIM_GET_FLAG(&htim3, TIM_FLAG_UPDATE) != RESET &&
//         __HAL_TIM_GET_IT_SOURCE(&htim3, TIM_IT_UPDATE) != RESET)
//     {
//         __HAL_TIM_CLEAR_IT(&htim3, TIM_IT_UPDATE);
//         if(ADC_Buffer[0] >= 1500 && ADC_Buffer[0] <= 2500)
//         {
//             speedX = 0;
//         }
//         if (ADC_Buffer[0] < 1500)
//         {
//             speedX -= ADC_Buffer[0] / 500;
//         }
//         else if (ADC_Buffer[0] > 2500)
//         {
//             speedX += (ADC_Buffer[0] - 2500) / 500;
//         }
//         if(speedX > 5) speedX = 5;
//         if(speedX < -5) speedX = -5;
//         posX += speedX;
//         if (ADC_Buffer[1] >= 1500 && ADC_Buffer[1] <= 2500)
//         {
//             speedY = 0;
//         }

//         if (ADC_Buffer[1] < 1500)
//         {
//             speedY -= ADC_Buffer[1] / 500;
//         }
//         else if (ADC_Buffer[1] > 2500)
//         {
//             speedY += (ADC_Buffer[1] - 2500) / 500;
//         }

//         if(speedY > 5) speedY = 5;
//         if(speedY < -5) speedY = -5;
//         posY += speedY;
//     }
// }

// void TIM4_IRQHandler(void)
// {
//     if (__HAL_TIM_GET_FLAG(&htim4, TIM_FLAG_UPDATE) != RESET &&
//         __HAL_TIM_GET_IT_SOURCE(&htim4, TIM_IT_UPDATE) != RESET)
//     {
//         __HAL_TIM_CLEAR_IT(&htim4, TIM_IT_UPDATE);
//       OLED_Update();
//     }
// }