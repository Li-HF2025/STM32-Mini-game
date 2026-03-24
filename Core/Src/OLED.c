#include "OLED.h"
#include "OLED_Font.h"
#include <stdio.h>
#include <string.h>
#define OLED_ADDRESS 0x78
#define OLED_WIDTH 128
#define OLED_PAGES 8

extern I2C_HandleTypeDef hi2c1;

uint8_t OLED_Page[OLED_PAGES][OLED_WIDTH];

static void OLED_WriteCommand(uint8_t command)
{
    HAL_I2C_Mem_Write(&hi2c1, OLED_ADDRESS, 0x00, I2C_MEMADD_SIZE_8BIT, &command, 1, HAL_MAX_DELAY);
}

static void OLED_SetCursor(uint8_t page, uint8_t column)
{
    OLED_WriteCommand((uint8_t)(0xB0 + page));
    OLED_WriteCommand((uint8_t)(0x00 + (column & 0x0F)));
    OLED_WriteCommand((uint8_t)(0x10 + ((column >> 4) & 0x0F)));
}

static void OLED_WriteData(uint8_t *data, uint16_t size)
{
    HAL_I2C_Mem_Write(&hi2c1, OLED_ADDRESS, 0x40, I2C_MEMADD_SIZE_8BIT, data, size, HAL_MAX_DELAY);
}


void OLED_Update(void){
    for (uint8_t page = 0; page < OLED_PAGES; page++){
        OLED_SetCursor(page, 0);
        OLED_WriteData(OLED_Page[page], OLED_WIDTH);
    }
}


void OLED_Init(void)
{
    HAL_Delay(100);
    OLED_WriteCommand(0xAE);
    OLED_WriteCommand(0xD5);
    OLED_WriteCommand(0x80);
    OLED_WriteCommand(0xA8);
    OLED_WriteCommand(0x3F);
    OLED_WriteCommand(0xD3);
    OLED_WriteCommand(0x00);
    OLED_WriteCommand(0x40);
    OLED_WriteCommand(0x8D);
    OLED_WriteCommand(0x14);
    OLED_WriteCommand(0x20);
    OLED_WriteCommand(0x00);
    OLED_WriteCommand(0xA1);
    OLED_WriteCommand(0xC8);
    OLED_WriteCommand(0xDA);
    OLED_WriteCommand(0x12);
    OLED_WriteCommand(0x81);
    OLED_WriteCommand(0xCF);
    OLED_WriteCommand(0xD9);
    OLED_WriteCommand(0xF1);
    OLED_WriteCommand(0xDB);
    OLED_WriteCommand(0x40);
    OLED_WriteCommand(0xA4);
    OLED_WriteCommand(0xA6);
    OLED_WriteCommand(0x2E);
    OLED_WriteCommand(0xAF);
    OLED_Clear();
}

void OLED_Clear(void)
{
    uint8_t empty[OLED_WIDTH];
    uint8_t page;

    memset(empty, 0x00, sizeof(empty));
    for (page = 0; page < OLED_PAGES; page++)
    {
        memcpy(OLED_Page[page], empty, OLED_WIDTH);
    }
    OLED_Update();
}

void OLED_Write_Char(uint8_t Line, uint8_t Column, char Char)
{
    uint8_t index;

    if (Line >= OLED_PAGES || Column > (OLED_WIDTH - 6))
    {
        return;
    }

    if (Char < 32 || Char > 126)
    {
        Char = '?';
    }

    index = (uint8_t)(Char - 32);
    memcpy(&OLED_Page[Line][Column], OLED_Font6x8[index], 6);
}

void OLED_WriteString(uint8_t Line, uint8_t Column, const char *String)
{
    uint8_t currentColumn = Column*6;

    while ((*String != '\0') && (Line < OLED_PAGES))
    {
        if (currentColumn > (OLED_WIDTH - 6))
        {
            currentColumn = 0;
            Line++;
            if (Line >= OLED_PAGES)
            {
                break;
            }
        }

        OLED_Write_Char(Line, currentColumn, *String);
        currentColumn += 6;
        String++;
    }
}

void OLED_WriteHex(uint8_t Line, uint8_t Column, uint32_t Value)
{
    char buffer[9];
    snprintf(buffer, sizeof(buffer), "%08lX", (unsigned long)Value);
    OLED_WriteString(Line, Column, buffer);
}

void OLED_WriteNum(uint8_t Line, uint8_t Column, int32_t Value)
{
    char buffer[12];
    snprintf(buffer, sizeof(buffer), "%ld", (long)Value);
    OLED_WriteString(Line, Column, buffer);
}


void OLED_DisplayImage(uint8_t BitLine, uint8_t BitColumn,const uint8_t *Image, uint8_t ImageWidth, uint8_t ImageHeight)
{
    uint8_t rowBytes = (uint8_t)((ImageWidth + 7) / 8);

    for (uint8_t y = 0; y < ImageHeight; y++) {
        for (uint8_t x = 0; x < ImageWidth; x++) {
            uint16_t byteIndex = (uint16_t)y * rowBytes + (x / 8);
            uint8_t bitIndex = (uint8_t)(x % 8);

            if (Image[byteIndex] & (1U << (7 - bitIndex))) {
                OLED_Page[(BitLine + y) / 8][BitColumn + x] |= (1U << ((BitLine + y) % 8));
            } else {
                OLED_Page[(BitLine + y) / 8][BitColumn + x] &= (uint8_t)~(1U << ((BitLine + y) % 8));
            }
        }
    }
}
void OLED_UpdateRect(uint8_t x, uint8_t y, uint8_t w, uint8_t h)
{
    uint8_t x_end = (uint8_t)(x + w - 1);
    uint8_t page_start = (uint8_t)(y / 8);
    uint8_t page_end = (uint8_t)((y + h - 1) / 8);

    if (x >= OLED_WIDTH || y >= (OLED_PAGES * 8)) return;
    if (x_end >= OLED_WIDTH) x_end = OLED_WIDTH - 1;
    if (page_end >= OLED_PAGES) page_end = OLED_PAGES - 1;

    for (uint8_t page = page_start; page <= page_end; page++)
    {
        OLED_SetCursor(page, x);
        OLED_WriteData(&OLED_Page[page][x], (uint16_t)(x_end - x + 1));
    }
}
void OLED_ClearImage(uint8_t BitLine, uint8_t BitColumn, uint8_t ImageWidth, uint8_t ImageHeight)
{
    for (uint8_t y = 0; y < ImageHeight; y++)
    {
        for (uint8_t x = 0; x < ImageWidth; x++)
        {
            OLED_Page[(BitLine + y) / 8][BitColumn + x] &= (uint8_t)~(1U << ((BitLine + y) % 8));
        }
    }
}