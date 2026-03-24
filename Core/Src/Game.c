#include "Game.h"
#include <stdlib.h>
int16_t posX;
int16_t posY;
int16_t lastX;
int16_t lastY;
uint8_t speedX;
uint8_t speedY;
uint16_t grade;
uint16_t history_grade[11];
static uint8_t foodX = 0;
static uint8_t foodY = 0;
static uint8_t foodValid = 0;
uint8_t volatile game_state = 0;
volatile uint8_t game_seconds;
const uint8_t MasterW=8;
const uint8_t MasterH=8;
const uint8_t foodW = 4;
const uint8_t foodH = 4;

static const uint8_t Master_Image[] = { 0xFF, 0xC3, 0xA5, 0x99, 0x99, 0xA5, 0xC3, 0xFF };
static const uint8_t Food_Image[] = { 0xB0, 0x70, 0xE0, 0xD0 };

void Read_History(){
    Flash_Read(0x0800F800, (uint8_t*)history_grade, sizeof(history_grade));
}

void Write_History(){
    Flash_Write(0x0800F800, (uint8_t*)&history_grade, sizeof(history_grade));
}

void Game_Clear(void)
{
    OLED_Clear();
    OLED_Update();
    TIM3_Init();
    posX = 60;
    posY = 28;
    lastX = posX;
    lastY = posY;
    speedX = 0;
    speedY = 0;
    grade = 0;
    foodValid = 0;
    game_state = 1;
    game_seconds = 0;
    Read_History();
    TIM4_Init();
}

int16_t curX, curY;
void Foot_Appear()
{
    static uint8_t seeded = 0;
    if (seeded == 0)
    {
        srand((unsigned int)((uint16_t)posX << 8) ^ (uint16_t)posY);
        seeded = 1;
    }

    if (foodValid == 0)
    {
        foodX = (uint8_t)(rand() % (128 - foodW));
        foodY = (uint8_t)(rand() % (64 - foodH));
        foodValid = 1;
    }

    OLED_DisplayImage(foodY, foodX, Food_Image, foodW, foodH);
    OLED_UpdateRect(foodX, foodY, foodW, foodH);
}

void Eat_Food(){
    foodValid = 0;
    OLED_ClearImage(foodY, foodX, foodW, foodH);
    OLED_UpdateRect(foodX, foodY, foodW, foodH);
}

void Food_Check(){
    if (foodValid == 1)
    {
        if (curX < foodX + foodW && curX + MasterW > foodX &&
            curY < foodY + foodH && curY + MasterH > foodY)
        {
            grade++;
            Eat_Food();
            Foot_Appear();
        }
    }else{
        Foot_Appear();
    }
}
void Game_Loop(){
    
    __disable_irq();
    curX = posX;
    curY = posY;
    __enable_irq();

    OLED_ClearImage((uint8_t)lastY, (uint8_t)lastX, MasterW, MasterH);
    OLED_DisplayImage((uint8_t)curY, (uint8_t)curX, Master_Image, MasterW, MasterH);

    uint8_t x0 = (lastX < curX) ? (uint8_t)lastX : (uint8_t)curX;
    uint8_t y0 = (lastY < curY) ? (uint8_t)lastY : (uint8_t)curY;
    uint8_t x1 = ((lastX + MasterW - 1) > (curX + MasterW - 1)) ? (uint8_t)(lastX + MasterW - 1) : (uint8_t)(curX + MasterW - 1);
    uint8_t y1 = ((lastY + MasterH - 1) > (curY + MasterH - 1)) ? (uint8_t)(lastY + MasterH - 1) : (uint8_t)(curY + MasterH - 1);

    OLED_UpdateRect(x0, y0, (uint8_t)(x1 - x0 + 1), (uint8_t)(y1 - y0 + 1));

    lastX = curX;
    lastY = curY;
    Food_Check();
    HAL_Delay(20);
}

void Game_Over(){
    TIM4_Stop();
    GameOver_Menu(grade);
    if (grade > history_grade[0]) {
        history_grade[0] = grade;
    }
    for (int i = 10; i >= 2; i--) {
        history_grade[i] = history_grade[i - 1];
    }
    history_grade[1] = grade;
    Write_History();
}