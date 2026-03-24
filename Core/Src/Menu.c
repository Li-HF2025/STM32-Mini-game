#include "main.h"
uint8_t choice_image[]={0xFF, 0xFF, 0xFF, 0x7E, 0x7E, 0x7E, 0x3C, 0x18};
extern uint8_t game_state;
extern uint16_t history_grade[11];
extern RTC_DateTypeDef DateToUpdate;
extern RTC_TimeTypeDef sTime;
void Main_Menu(void)
{
    OLED_Clear();
    OLED_WriteString(2,4,"Please Choose:");
    OLED_WriteString(3,4,"1. Game Mode");
    OLED_WriteString(4,4,"2. Study Mode");
    OLED_WriteString(5,4,"3. Exit");
    OLED_Update();
}
void GameOver_Menu(uint16_t score)
{
    OLED_Clear();
    OLED_WriteString(1, 4, "Game Over!");
    char scoreStr[20];
    snprintf(scoreStr, sizeof(scoreStr), "Score: %u", score);
    OLED_WriteString(2, 4, scoreStr);
    OLED_WriteString(4, 4, "History_Max:");
    OLED_WriteHex(5, 4, history_grade[0]);
    OLED_WriteString(7, 1, "Press Key To Return");
    OLED_Update();
}
void Time_Menu(){
    OLED_Clear();
    OLED_WriteString(1, 4, "Current Time:");
    OLED_WriteString(4, 4, "Current Date:");
    char timeStr[20];
    char dateStr[20];
    while(pressCheck()==0){
        GetTime();
        snprintf(timeStr, sizeof(timeStr), "%02u:%02u:%02u", sTime.Hours, sTime.Minutes, sTime.Seconds);
        OLED_WriteString(2, 4, timeStr);

        snprintf(dateStr, sizeof(dateStr), "%02u/%02u/%02u", DateToUpdate.Month, DateToUpdate.Date, DateToUpdate.Year);
        OLED_WriteString(5, 4, dateStr);
        OLED_Update();
    }
}

uint8_t Menu_choice(){
    Press_Enable();
    uint8_t Choice_position = 3;
    while (pressCheck()==0){
        OLED_DisplayImage(Choice_position*8, 2*8, choice_image, 8, 8);
        if(Rocker_Y()==1){
            OLED_ClearImage(Choice_position*8, 2*8, 8, 8);
            Choice_position--;
        }else if (Rocker_Y()==2)
        {
            OLED_ClearImage(Choice_position*8, 2*8, 8, 8);
            Choice_position++;
            
        }
        if(Choice_position<3){
            OLED_ClearImage(Choice_position*8, 2*8, 8, 8);
            Choice_position=5;
            
        }
        if(Choice_position>5){
            OLED_ClearImage(Choice_position*8, 2*8, 8, 8);
            Choice_position=3;
            
        }
        OLED_Update();
        HAL_Delay(150);
    }

    Press_Disable();
    return Choice_position;
}