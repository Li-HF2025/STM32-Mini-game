#ifndef __FLASH_H
#define __FLASH_H

#include "main.h"

#define FLASH_INTERNAL_BASE_ADDR   FLASH_BASE
#define FLASH_INTERNAL_END_ADDR    FLASH_BANK1_END
#define FLASH_INTERNAL_PAGE_SIZE   1024U

void Flash_Init(void);

void Flash_Read(uint32_t address, uint8_t *buffer, uint32_t size);

HAL_StatusTypeDef Flash_Write(uint32_t address, const uint8_t *data, uint32_t size);

HAL_StatusTypeDef Flash_Delete(uint32_t address, uint32_t size);

#endif
