#include "Serial.h"
extern UART_HandleTypeDef huart1;
extern char Serial_Data[100];

static volatile uint8_t Serial_Flag = 0;
uint8_t start = '@';
uint8_t end[] = "\r\n";

void Serial_Init(void){
    __HAL_UART_ENABLE_IT(&huart1, UART_IT_RXNE);
}

void Serial_SendData(const uint8_t* data, uint16_t size){
    HAL_UART_Transmit(&huart1, (uint8_t*)&start, 1, 100);
    HAL_UART_Transmit(&huart1, (uint8_t*)data, size, 500);
    HAL_UART_Transmit(&huart1, (uint8_t*)end, 2, 100);
}

uint8_t Serial_GetFlag(void){
    if (Serial_Flag) {
        Serial_Flag = 0;
        return 1;
    }
    return 0;
}


void USART1_IRQHandler(){
    static uint8_t RxState = 0;
    static uint8_t RxCount = 0;
    uint8_t RxData;

    if (__HAL_UART_GET_FLAG(&huart1, UART_FLAG_RXNE) != RESET) {
        RxData = (uint8_t)(huart1.Instance->DR & 0xFF);

        if (RxState == 0) {
            if (RxData == '@') {
                RxState = 1;
                RxCount = 0;
            }
        } else if (RxState == 1) {
            if (RxData == '\r') {
                RxState = 2;
            } else if (RxCount < (uint8_t)(100 - 1)) {
                Serial_Data[RxCount++] = RxData;
            } else {
                RxState = 0;
                RxCount = 0;
            }
        } else {
            if (RxData == '\n') {
                Serial_Data[RxCount] = '\0';
                Serial_Flag = 1;
            }
            RxState = 0;
            RxCount = 0;
        }
    }
}