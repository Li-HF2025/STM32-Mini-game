#ifndef __REAL_TIME_H
#define __REAL_TIME_H
#include "main.h"
void GetTime();
void SetTime(uint8_t hour, uint8_t minute, uint8_t second);
void SetDate(uint8_t weekday, uint8_t month, uint8_t date, uint8_t year);
#endif /* __REAL_TIME_H */