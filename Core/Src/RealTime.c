#include "main.h"
extern RTC_HandleTypeDef hrtc;
RTC_DateTypeDef DateToUpdate = {0};
RTC_TimeTypeDef sTime = {0};
void GetTime(){
    HAL_RTC_GetTime(&hrtc, &sTime, RTC_FORMAT_BIN);
    HAL_RTC_GetDate(&hrtc, &DateToUpdate, RTC_FORMAT_BIN);
}
void SetTime(uint8_t hour, uint8_t minute, uint8_t second){
    sTime.Hours = hour;
    sTime.Minutes = minute;
    sTime.Seconds = second;
    if (HAL_RTC_SetTime(&hrtc, &sTime, RTC_FORMAT_BIN) != HAL_OK)
    {
        Error_Handler();
    }
}
void SetDate(uint8_t weekday, uint8_t month, uint8_t date, uint8_t year){
    DateToUpdate.WeekDay = weekday;
    DateToUpdate.Month = month;
    DateToUpdate.Date = date;
    DateToUpdate.Year = year;
    if (HAL_RTC_SetDate(&hrtc, &DateToUpdate, RTC_FORMAT_BIN) != HAL_OK)
    {
        Error_Handler();
    }
}