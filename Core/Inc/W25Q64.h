#ifndef __W25Q64_H
#define __W25Q64_H
#include "main.h"
#include "W25Q64_Ins.h"
void W25Q64_Start();
void W25Q64_Stop();
void W25Q64_Init();
void W25Q64_WriteByte(uint8_t Data);
void W25Q64_ReadByte(uint8_t* Data);
void W25Q64_WriteEnable();
void W25Q64_WriteDisable();
void W25Q64_WaitBuzy();
void W25Q64_WriteData(uint32_t Address,uint8_t* Data,uint16_t Size);
void W25Q64_ReadData(uint32_t Address,uint8_t* Data,uint16_t Size);
void W25Q64_EraseSector(uint32_t Address);
void W25Q64_ReadID(uint8_t* ManufacturerID,uint16_t* DeviceID);
#endif