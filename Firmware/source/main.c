/*
 * File:    main.c
 * Purpose: Main application loop and scheduling/illumination control logic on LPC2148.
 */

#include <LPC214x.h>     /* LPC2148 SFR definitions */
#include "types.h"       /* Fixed-width integer and float typedefs */
#include "delay.h"       /* Blocking delay routines */
#include "lcd.h"         /* LCD display functions */
#include "lcd_defines.h" /* LCD commands and pin definitions */
#include "kpm.h"         /* Keypad scanning functions */
#include "kpm_defines.h" /* Keypad row/column pin definitions */
#include "adc.h"         /* ADC driver prototypes */
#include "adc_defines.h" /* ADC register/clock macros */
#include "ldr.h"         /* LDR sensor and LCD status display routines */
#include "rtc.h"         /* On-chip RTC time/date/day routines */
#include "eint.h"        /* EINT3 menu trigger interrupt */
#include "menu.h"        /* Interactive keypad configuration menu */

#define STREET_LIGHT_PIN 23 /* Street light control pin P0.23 */

/* Output helpers for street light relay/LED on P0.23 */
#define LIGHT_ON()   { IOSET0 = (1 << STREET_LIGHT_PIN); } /* Drive P0.23 high to turn light ON */
#define LIGHT_OFF()  { IOCLR0 = (1 << STREET_LIGHT_PIN); } /* Drive P0.23 low to turn light OFF */

void System_Init(void);            /* Initializes peripherals, interrupts, and default output state */
void Check_StreetLight_Logic(void); /* Applies schedule window and LDR illumination threshold */

/* Global runtime state shared across main.c, rtc.c, ldr.c, and menu.c */
s32 hour, min, sec, date, month, year, day; /* Current RTC time, calendar date, and day-of-week */
u32 on_hour = 18, on_min = 0;                /* Scheduled light-ON time: 18:00 (6:00 PM) */
u32 off_hour = 6,  off_min = 0;              /* Scheduled light-OFF time: 06:00 (6:00 AM) */
u16 ldr_threshold = 250;                     /* ADC threshold below which low light turns lamp ON */

int main(void)
{
    System_Init(); /* Bring up LCD, keypad, LDR/ADC, RTC, EINT3, and light output */

    while (1)
    {
        /* Enter configuration menu whenever EINT3 button on P0.30 has been pressed */
        if (menu_flag) {
            Enter_Config_Menu(); /* Let user adjust RTC, ON/OFF schedule, or LDR threshold */
            menu_flag = 0;       /* Clear flag after returning so menu does not re-open immediately */
        }

        /* Read live time, date, and day from LPC2148 RTC registers */
        GetRTCTimeInfo(&hour, &min, &sec);
        GetRTCDateInfo(&date, &month, &year);
        GetRTCDay(&day);

        /* Evaluate schedule and ambient light to drive P0.23 accurately */
        Check_StreetLight_Logic();

        /* --- STATE 1: Display RTC Time, Day, and Date --- */
        DisplayRTCTime(hour, min, sec); /* Show HH:MM:SS on Line 1 */
        DisplayRTCDay(day);             /* Show 3-letter weekday on Line 1 right side */
        CmdLCD(0xC0);                   /* Move cursor to Line 2 start */
        StrLCD((u8 *)"                "); /* Clear Line 2 before writing date */
        CmdLCD(0xC0);                   /* Return to Line 2, Column 0 */
        DisplayRTCDate(date, month, year); /* Show DD/MM/YYYY on Line 2 */
        delay_ms(500);                  /* Hold time+date screen for ~0.5 s */

        /* --- STATE 2: Display RTC Time, Day, and LDR Status --- */
        DisplayRTCTime(hour, min, sec); /* Refresh time on Line 1 */
        DisplayRTCDay(day);             /* Refresh weekday on Line 1 */
        Display_LDR();                  /* Show LDR ADC count, bulb icon, and ON/OFF state on Line 2 */
        delay_ms(500);                  /* Hold time+LDR screen for ~0.5 s */
    }
}

void System_Init(void)
{
    menu_flag = 0;       /* Ensure menu flag starts cleared on reset/power-up */

    InitLCD();           /* Initialize 16x2 character LCD */
    InitKPM();           /* Initialize 4x4 matrix keypad on Port 1 */
    Init_LDR();          /* Initialize ADC0 (AD0.1), CGRAM bulb icon, and P0.23 direction */
    RTC_Init();          /* Start RTC clock source and counters */

    Init_EINT3();        /* Configure P0.30 falling-edge EINT3 and VIC vector */

    IODIR0 |= (1 << STREET_LIGHT_PIN); /* Ensure P0.23 is configured as output */
    LIGHT_OFF();         /* Start in safe OFF state at boot */

    /* Optional test time setup kept commented for normal/custom runtime use */
    // SetRTCTimeInfo(16, 29, 0);
    // SetRTCDateInfo(21, 4, 2026);
    // SetRTCDay(2);
}

void Check_StreetLight_Logic(void)
{
    u16 ldr_val;          /* Latest 10-bit LDR reading */
    f32 voltage;          /* Measured voltage on P0.28 */
    u32 current_time_mins;/* Current RTC time converted to minutes since 00:00 */
    u32 on_time_mins;     /* Configured ON schedule converted to minutes since midnight */
    u32 off_time_mins;    /* Configured OFF schedule converted to minutes since midnight */
    u8 time_match = 0;    /* Non-zero when current time lies inside active ON window */

    Read_LDR(&ldr_val, &voltage); /* Read current illumination level from AD0.1 */

    /* Convert HH:MM values into minutes since midnight for simple interval comparison */
    current_time_mins = (hour * 60) + min;
    on_time_mins      = (on_hour * 60) + on_min;
    off_time_mins     = (off_hour * 60) + off_min;

    /* Check if current time is inside schedule window (supports overnight wrap like 18:00 -> 06:00) */
    if (on_time_mins > off_time_mins) {
        if (current_time_mins >= on_time_mins || current_time_mins < off_time_mins)
            time_match = 1; /* Overnight window: active from ON time through midnight until OFF time */
    } else {
        if (current_time_mins >= on_time_mins && current_time_mins < off_time_mins)
            time_match = 1; /* Same-day window: active between ON time and OFF time */
    }

    /* Priority 1: Outside scheduled operating hours, always keep street light OFF */
    if (!time_match) {
        LIGHT_OFF();
    }
    /* Priority 2: Inside scheduled hours, turn ON only when illumination is below threshold */
    else {
        if (ldr_val < ldr_threshold) {
            LIGHT_ON();  /* Dark enough inside schedule window -> switch light ON */
        }
        else {
            LIGHT_OFF(); /* Bright enough (at or above threshold) -> save power with light OFF */
        }
    }
}

