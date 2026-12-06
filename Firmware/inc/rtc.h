/*
 * File:    rtc.h
 * Purpose: Public declarations for RTC initialization, read/write accessors, and LCD display helpers.
 */

#ifndef RTC_H /* Guard against multiple inclusion of rtc.h */
#define RTC_H

#include "types.h" /* Provides s32 and u32 typedefs */

void RTC_Init(void);                                      /* Initializes and starts the RTC peripheral */
void GetRTCTimeInfo(s32 *hour, s32 *minute, s32 *second); /* Reads HOUR, MIN, and SEC from RTC */
void DisplayRTCTime(u32 hour, u32 minute, u32 second);     /* Displays HH:MM:SS on Line 1 */
void GetRTCDateInfo(s32 *date, s32 *month, s32 *year);    /* Reads DOM, MONTH, and YEAR from RTC */
void DisplayRTCDate(u32 date, u32 month, u32 year);        /* Displays DD/MM/YYYY on Line 2 */
void SetRTCTimeInfo(u32 hour, u32 minute, u32 second);     /* Writes HOUR, MIN, and SEC to RTC */
void SetRTCDateInfo(u32 date, u32 month, u32 year);        /* Writes DOM, MONTH, and YEAR to RTC */
void GetRTCDay(s32 *day);                                  /* Reads DOW register from RTC */
void DisplayRTCDay(u32 day);                               /* Displays 3-letter weekday on Line 1 */
void SetRTCDay(u32 day);                                   /* Writes DOW register to RTC */

#endif /* RTC_H */
