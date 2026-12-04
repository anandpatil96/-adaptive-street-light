/*
 * File:    rtc.c
 * Purpose: On-chip RTC initialization, time/date/day accessors, and formatted LCD display routines.
 */

#include <LPC21xx.h>     /* Provides RTC registers (CCR, HOUR, MIN, SEC, DOM, MONTH, YEAR, DOW) */
#include "types.h"       /* Provides s32 and u32 types */
#include "lcd.h"         /* Provides CmdLCD, CharLCD, StrLCD, and U32LCD */
#include "lcd_defines.h" /* Provides GOTO_LINE1_POS0 and GOTO_LINE2_POS0 */
#include "rtc.h"         /* Declares RTC functions */

#define FOSC 12000000 /* External crystal frequency (12 MHz) */
#define CCLK (FOSC * 5) /* CPU clock (60 MHz) */
#define PCLK (CCLK / 4) /* Peripheral clock (15 MHz) */

#define PREINT_VAL  ((int) ((PCLK / 32768) - 1)) /* Integer prescaler for 32.768 kHz RTC tick from PCLK */
#define PREFRAC_VAL (PCLK - ((PREINT_VAL + 1) * 32768)) /* Fractional prescaler remainder for accurate 1 Hz step */

#define RTC_ENABLE (1 << 0) /* Bit 0 of CCR: enables RTC time/calendar counters */
#define RTC_RESET  (1 << 1) /* Bit 1 of CCR: resets internal clock divider counter */
#define RTC_CLKSRC (1 << 4) /* Bit 4 of CCR: selects 32.768 kHz external oscillator on LPC2148 */

#define LPC2129 0 /* Target selector constant for LPC2129 */
#define LPC2148 1 /* Target selector constant for LPC2148 */
#define CPU     LPC2148 /* Active microcontroller target selected for this build */

/* 1-based weekday lookup table so DOW values 1..7 map directly to MON..SUN */
char week_days[][4] = {"", "MON", "TUE", "WED", "THU", "FRI", "SAT", "SUN"};

void RTC_Init(void)
{
    CCR = RTC_RESET; /* Reset prescaler state cleanly before starting RTC */
    #if (CPU == LPC2129)
    PREINT = PREINT_VAL;   /* Load integer clock divider for LPC2129 */
    PREFRAC = PREFRAC_VAL; /* Load fractional clock divider for LPC2129 */
    CCR = RTC_ENABLE;      /* Start RTC counters on LPC2129 */
    #elif (CPU == LPC2148)
    CCR = RTC_ENABLE | RTC_CLKSRC; /* Enable RTC and clock it from the 32.768 kHz crystal source */
    #endif
}

void GetRTCTimeInfo(s32 *hour, s32 *minute, s32 *second)
{
    *hour = HOUR;     /* Copy current RTC hour register */
    *minute = MIN;    /* Copy current RTC minute register */
    *second = SEC;    /* Copy current RTC second register */
}

void DisplayRTCTime(u32 hour, u32 minute, u32 second)
{
    CmdLCD(GOTO_LINE1_POS0);      /* Position cursor at Line 1, Column 0 */
    CharLCD((hour / 10) + '0');   /* Tens digit of hour */
    CharLCD((hour % 10) + '0');   /* Ones digit of hour */
    CharLCD(':');                 /* Hour-minute separator */
    CharLCD((minute / 10) + '0'); /* Tens digit of minute */
    CharLCD((minute % 10) + '0'); /* Ones digit of minute */
    CharLCD(':');                 /* Minute-second separator */
    CharLCD((second / 10) + '0'); /* Tens digit of second */
    CharLCD((second % 10) + '0'); /* Ones digit of second */
}

void GetRTCDateInfo(s32 *date, s32 *month, s32 *year)
{
    *date = DOM;      /* Copy Day-of-Month (1..31) from RTC */
    *month = MONTH;   /* Copy Month (1..12) from RTC */
    *year = YEAR;     /* Copy Year from RTC */
}

void DisplayRTCDate(u32 date, u32 month, u32 year)
{
    CmdLCD(GOTO_LINE2_POS0);      /* Position cursor at Line 2, Column 0 */
    CharLCD((date / 10) + '0');   /* Tens digit of date */
    CharLCD((date % 10) + '0');   /* Ones digit of date */
    CharLCD('/');                 /* Date-month separator */
    CharLCD((month / 10) + '0');  /* Tens digit of month */
    CharLCD((month % 10) + '0');  /* Ones digit of month */
    CharLCD('/');                 /* Month-year separator */
    U32LCD(year);                 /* Print 4-digit year */
}

void SetRTCTimeInfo(u32 hour, u32 minute, u32 second)
{
    HOUR = hour; /* Update RTC hour register */
    MIN  = minute; /* Update RTC minute register */
    SEC  = second; /* Update RTC second register */
}

void SetRTCDateInfo(u32 date, u32 month, u32 year)
{
    DOM   = date;  /* Update RTC day-of-month register */
    MONTH = month; /* Update RTC month register */
    YEAR  = year;  /* Update RTC year register */
}

void GetRTCDay(s32 *day)
{
    *day = DOW; /* Copy Day-of-Week register (1..7) */
}

void DisplayRTCDay(u32 day)
{
    CmdLCD(GOTO_LINE1_POS0 + 11); /* Place weekday label toward right end of Line 1 */
    if (day >= 1 && day <= 7) {
        StrLCD((u8 *)week_days[day]); /* Display MON..SUN for valid day index */
    } else {
        StrLCD("---"); /* Fallback indicator when DOW is outside 1..7 */
    }
}

void SetRTCDay(u32 day)
{
    DOW = day; /* Write new Day-of-Week value to RTC */
}

