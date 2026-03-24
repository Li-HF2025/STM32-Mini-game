#include "Flash.h"
#include <string.h>

static uint8_t flash_page_cache[FLASH_INTERNAL_PAGE_SIZE];

static HAL_StatusTypeDef Flash_IsRangeValid(uint32_t address, uint32_t size)
{
	if (size == 0U)
	{
		return HAL_OK;
	}

	if (address < FLASH_INTERNAL_BASE_ADDR)
	{
		return HAL_ERROR;
	}

	if ((address + size - 1U) > FLASH_INTERNAL_END_ADDR)
	{
		return HAL_ERROR;
	}

	return HAL_OK;
}

static HAL_StatusTypeDef Flash_ErasePagesUnlocked(uint32_t start_page_addr, uint32_t page_count)
{
	FLASH_EraseInitTypeDef erase_init = {0};
	uint32_t page_error = 0U;

	erase_init.TypeErase = FLASH_TYPEERASE_PAGES;
	erase_init.PageAddress = start_page_addr;
	erase_init.NbPages = page_count;

	if (HAL_FLASHEx_Erase(&erase_init, &page_error) != HAL_OK)
	{
		return HAL_ERROR;
	}

	return HAL_OK;
}

static HAL_StatusTypeDef Flash_ProgramPageUnlocked(uint32_t page_addr, const uint8_t *page_data)
{
	for (uint32_t i = 0U; i < FLASH_INTERNAL_PAGE_SIZE; i += 2U)
	{
		uint16_t half_word = (uint16_t)page_data[i] | ((uint16_t)page_data[i + 1U] << 8U);

		if (HAL_FLASH_Program(FLASH_TYPEPROGRAM_HALFWORD, page_addr + i, half_word) != HAL_OK)
		{
			return HAL_ERROR;
		}
	}

	return HAL_OK;
}

void Flash_Init(void)
{
}

void Flash_Read(uint32_t address, uint8_t *buffer, uint32_t size)
{
	if ((buffer == NULL) || (size == 0U))
	{
		return;
	}

	if (Flash_IsRangeValid(address, size) != HAL_OK)
	{
		return;
	}

	memcpy(buffer, (const void *)address, size);
}

HAL_StatusTypeDef Flash_Delete(uint32_t address, uint32_t size)
{
	if (size == 0U)
	{
		return HAL_OK;
	}

	if (Flash_IsRangeValid(address, size) != HAL_OK)
	{
		return HAL_ERROR;
	}

	uint32_t start_page_addr = address - (address % FLASH_INTERNAL_PAGE_SIZE);
	uint32_t end_addr = address + size - 1U;
	uint32_t end_page_addr = end_addr - (end_addr % FLASH_INTERNAL_PAGE_SIZE);
	uint32_t page_count = ((end_page_addr - start_page_addr) / FLASH_INTERNAL_PAGE_SIZE) + 1U;

	HAL_FLASH_Unlock();
	__HAL_FLASH_CLEAR_FLAG(FLASH_FLAG_EOP | FLASH_FLAG_PGERR | FLASH_FLAG_WRPERR);

	HAL_StatusTypeDef status = Flash_ErasePagesUnlocked(start_page_addr, page_count);

	HAL_FLASH_Lock();
	return status;
}

HAL_StatusTypeDef Flash_Write(uint32_t address, const uint8_t *data, uint32_t size)
{
	if ((data == NULL) || (size == 0U))
	{
		return HAL_OK;
	}

	if (Flash_IsRangeValid(address, size) != HAL_OK)
	{
		return HAL_ERROR;
	}

	HAL_StatusTypeDef status = HAL_OK;
	uint32_t current_address = address;
	uint32_t remain = size;
	uint32_t data_offset = 0U;

	HAL_FLASH_Unlock();
	__HAL_FLASH_CLEAR_FLAG(FLASH_FLAG_EOP | FLASH_FLAG_PGERR | FLASH_FLAG_WRPERR);

	while (remain > 0U)
	{
		uint32_t page_addr = current_address - (current_address % FLASH_INTERNAL_PAGE_SIZE);
		uint32_t offset_in_page = current_address - page_addr;
		uint32_t write_len = FLASH_INTERNAL_PAGE_SIZE - offset_in_page;

		if (write_len > remain)
		{
			write_len = remain;
		}

		memcpy(flash_page_cache, (const void *)page_addr, FLASH_INTERNAL_PAGE_SIZE);
		memcpy(&flash_page_cache[offset_in_page], &data[data_offset], write_len);

		if (memcmp((const void *)page_addr, flash_page_cache, FLASH_INTERNAL_PAGE_SIZE) != 0)
		{
			status = Flash_ErasePagesUnlocked(page_addr, 1U);
			if (status != HAL_OK)
			{
				break;
			}

			status = Flash_ProgramPageUnlocked(page_addr, flash_page_cache);
			if (status != HAL_OK)
			{
				break;
			}
		}

		current_address += write_len;
		data_offset += write_len;
		remain -= write_len;
	}

	HAL_FLASH_Lock();
	return status;
}
