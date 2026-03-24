#ifndef SERIAL_H
#define SERIAL_H
#include "main.h"
void Serial_Init(void);
void Serial_SendData(const uint8_t* data, uint16_t size);
uint8_t Serial_GetFlag(void);
#endif