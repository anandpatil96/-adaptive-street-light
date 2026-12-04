/*
 * File:    menu.c
 * Purpose: Interactive LCD + 4x4 keypad configuration menu for RTC, ON/OFF times, and LDR threshold.
 */

#include <LPC21XX.H>     /* LPC21xx register definitions */
#include "types.h"       /* Fixed-width data types */
#include "delay.h"       /* Delay routines for UI responsiveness and debounce */
#include "lcd.h"         /* LCD rendering functions */
#include "lcd_defines.h" /* LCD command definitions */
#include "kpm.h"         /* Keypad scanning helper (KeyScan) */
#include "rtc.h"         /* RTC getter/setter functions */
#include "menu.h"        /* Menu module declarations */

/* Shared state variables defined in main.c */
extern s32 hour, min, sec, date, month, year, day;
extern u32 on_hour, on_min;
extern u32 off_hour, off_min;
extern u16 ldr_threshold;

/* Generic numeric editor on Line 2 with min/max bounds, 'C' clear, '=' save, and 'A' cancel */
static u8 Edit_Value_LCD(char *prompt, u32 *val, u32 min_val, u32 max_val)
{
    char key;                  /* Key returned by KeyScan() */
    u32 temp = *val;           /* Working copy so cancelling ('A') leaves *val unchanged */
    u8 editing_started = 0;    /* Clears initial prefilled value on the very first digit press */

    if (temp < min_val) temp = min_val; /* Clamp initial value to lower allowed bound */
    if (temp > max_val) temp = max_val; /* Clamp initial value to upper allowed bound */

    CmdLCD(0x01);              /* Clear LCD before displaying edit prompt */
    delay_ms(10);              /* Allow LCD clear command time to settle */
    StrLCD((u8 *)prompt);      /* Print field label on Line 1 */

    while (1) {
        CmdLCD(0xC0);          /* Move to Line 2 start */
        StrLCD((u8 *)"                "); /* Clear Line 2 to prevent leftover digits */
        CmdLCD(0xC0);          /* Return to Line 2, Column 0 */
        StrLCD((u8 *)"Val: ");/* Print value prefix */
        U32LCD(temp);          /* Display current editable number */

        delay_ms(150);         /* Brief pause before reading next key */
        key = KeyScan();       /* Wait for and read next keypad press */

        if (key >= '0' && key <= '9') {
            if (!editing_started) {
                temp = (key - '0');     /* Replace old displayed value with first typed digit */
                editing_started = 1;    /* Subsequent digits append to temp */
            } else {
                u32 new_temp = (temp * 10) + (key - '0'); /* Shift left in base 10 and add digit */
                if (new_temp <= max_val) {
                    temp = new_temp;    /* Accept only if within upper bound */
                }
            }
            delay_ms(200);              /* Simple debounce delay after digit entry */
        }
        else if (key == 'C') {
            temp = min_val;             /* Reset working value to minimum bound */
            editing_started = 1;        /* Treat next digit as fresh input */
            delay_ms(200);
        }
        else if (key == '=') {
            if (temp >= min_val && temp <= max_val) {
                *val = temp;            /* Commit edited value back to caller variable */
                return 1;               /* Indicate confirmed/saved edit */
            }
        }
        else if (key == 'A') {
            return 0;                   /* Abort editing without modifying *val */
        }
    }
}

/* Submenu for configuring Light-ON hour and minute */
static void Set_Light_on_Submenu(void)
{
    u8 key;
    u8 sub_index = 0;
    const u8 item_count = 3;

    while (1)
    {
        CmdLCD(0x01);
        delay_ms(10);
        StrLCD((u8 *)"--SET LIGHT ON--");
        CmdLCD(0xC0);

        if (sub_index == 0)      StrLCD((u8 *)"1.Edit Hour     ");
        else if (sub_index == 1) StrLCD((u8 *)"2.Edit Minutes  ");
        else if (sub_index == 2) StrLCD((u8 *)"3.Back          ");

        delay_ms(200);
        key = KeyScan();
        delay_ms(200);
        key = KeyScan();

        if (key == '+') {
            sub_index++;
            if (sub_index >= item_count) sub_index = 0; /* Wrap around past last item */
        }
        else if (key == '-') {
            if (sub_index == 0) sub_index = item_count - 1; /* Wrap around before first item */
            else sub_index--;
        }
        else if (key == 'A') {
            return; /* Return to main menu */
        }
        else if (key == '=') {
            if (sub_index == 0) {
                u32 oh = on_hour;
                if (Edit_Value_LCD("ON Hour(0-23):", &oh, 0, 23)) on_hour = oh;
            }
            else if (sub_index == 1) {
                u32 om;
                if (Edit_Value_LCD("ON Min(0-59):", &om, 0, 59)) on_min = om;
            }
            else if (sub_index == 2) {
                return; /* Back option selected */
            }
        }
    }
}

/* Submenu for configuring Light-OFF hour and minute */
static void Set_Light_Off_Submenu(void)
{
    u8 key;
    u8 sub_index = 0;
    const u8 item_count = 3;

    while (1)
    {
        CmdLCD(0x01);
        delay_ms(10);
        StrLCD((u8 *)"--SET LIGHT OFF-");
        CmdLCD(0xC0);

        if (sub_index == 0)      StrLCD((u8 *)"1.Edit Hour     ");
        else if (sub_index == 1) StrLCD((u8 *)"2.Edit Minutes  ");
        else if (sub_index == 2) StrLCD((u8 *)"3.Back          ");

        delay_ms(200);
        key = KeyScan();
        delay_ms(200);
        key = KeyScan();

        if (key == '+') {
            sub_index++;
            if (sub_index >= item_count) sub_index = 0; /* Wrap forward through submenu */
        }
        else if (key == '-') {
            if (sub_index == 0) sub_index = item_count - 1; /* Wrap backward through submenu */
            else sub_index--;
        }
        else if (key == 'A') {
            return; /* Return to main menu */
        }
        else if (key == '=') {
            if (sub_index == 0) {
                u32 offh = off_hour;
                if (Edit_Value_LCD("ON Hour(0-23):", &offh, 0, 23)) off_hour = offh;
            }
            else if (sub_index == 1) {
                u32 offm;
                if (Edit_Value_LCD("ON Min(0-59):", &offm, 0, 59)) off_min = offm;
            }
            else if (sub_index == 2) {
                return; /* Back option selected */
            }
        }
    }
}

/* Submenu for editing RTC Hour, Minute, or Second */
static void RTC_Time_Submenu(void)
{
    char key;
    u8 sub_index = 0;
    const u8 item_count = 4;

    while (1) {
        CmdLCD(0x01);
        delay_ms(10);
        StrLCD((u8 *)"--SET RTC TIME--");
        CmdLCD(0xC0);

        if (sub_index == 0)      StrLCD((u8 *)"1.Edit Hour     ");
        else if (sub_index == 1) StrLCD((u8 *)"2.Edit Minute   ");
        else if (sub_index == 2) StrLCD((u8 *)"3.Edit Second   ");
        else if (sub_index == 3) StrLCD((u8 *)"4.Back          ");

        delay_ms(200);
        key = KeyScan();

        if (key == '+') {
            sub_index++;
            if (sub_index >= item_count) sub_index = 0;
        }
        else if (key == '-') {
            if (sub_index == 0) sub_index = item_count - 1;
            else sub_index--;
        }
        else if (key == 'A') {
            return;
        }
        else if (key == '=') {
            if (sub_index == 0) {
                u32 h = (u32)hour;
                if (Edit_Value_LCD("Set Hour(0-23):", &h, 0, 23)) {
                    hour = (s32)h;
                    SetRTCTimeInfo(hour, min, sec); /* Write updated hour to RTC hardware */
                }
            }
            else if (sub_index == 1) {
                u32 m = (u32)min;
                if (Edit_Value_LCD("Set Min(0-59):", &m, 0, 59)) {
                    min = (s32)m;
                    SetRTCTimeInfo(hour, min, sec); /* Write updated minute to RTC hardware */
                }
            }
            else if (sub_index == 2) {
                u32 s = (u32)sec;
                if (Edit_Value_LCD("Set Sec(0-59):", &s, 0, 59)) {
                    sec = (s32)s;
                    SetRTCTimeInfo(hour, min, sec); /* Write updated second to RTC hardware */
                }
            }
            else if (sub_index == 3) {
                return;
            }
        }
    }
}

/* Submenu for editing RTC Date, Month, Year, or Day-of-Week */
static void RTC_Date_Submenu(void)
{
    char key;
    u8 sub_index = 0;
    const u8 item_count = 5;

    while (1) {
        CmdLCD(0x01);
        delay_ms(10);
        StrLCD((u8 *)"--SET RTC DATE--");
        CmdLCD(0xC0);

        if (sub_index == 0)      StrLCD((u8 *)"1.Edit Date     ");
        else if (sub_index == 1) StrLCD((u8 *)"2.Edit Month    ");
        else if (sub_index == 2) StrLCD((u8 *)"3.Edit Year     ");
        else if (sub_index == 3) StrLCD((u8 *)"4.Edit Day      ");
        else if (sub_index == 4) StrLCD((u8 *)"5.Back          ");

        delay_ms(200);
        key = KeyScan();

        if (key == '+') {
            sub_index++;
            if (sub_index >= item_count) sub_index = 0;
        }
        else if (key == '-') {
            if (sub_index == 0) sub_index = item_count - 1;
            else sub_index--;
        }
        else if (key == 'A') {
            return;
        }
        else if (key == '=') {
            if (sub_index == 0) {
                u32 d = (u32)date;
                if (Edit_Value_LCD("Set Date(1-31):", &d, 1, 31)) {
                    date = (s32)d;
                    SetRTCDateInfo(date, month, year); /* Commit updated day-of-month to RTC */
                }
            }
            else if (sub_index == 1) {
                u32 mo = (u32)month;
                if (Edit_Value_LCD("Set Month(1-12):", &mo, 1, 12)) {
                    month = (s32)mo;
                    SetRTCDateInfo(date, month, year); /* Commit updated month to RTC */
                }
            }
            else if (sub_index == 2) {
                u32 y = (u32)year;
                if (Edit_Value_LCD("Set Year:", &y, 2000, 2099)) {
                    year = (s32)y;
                    SetRTCDateInfo(date, month, year); /* Commit updated year to RTC */
                }
            }
            else if (sub_index == 3) {
                u32 dy = (u32)day;
                if (Edit_Value_LCD("Set Day(1-7):", &dy, 1, 7)) {
                    day = (s32)dy;
                    SetRTCDay(day);                   /* Commit updated day-of-week (DOW) to RTC */
                }
            }
            else if (sub_index == 4) {
                return;
            }
        }
    }
}

/* Top-level configuration menu navigated with '+' / '-', confirmed with '=', exited with option 6 */
void Enter_Config_Menu(void)
{
    char key;
    u8 main_index = 0;

    while (1) {
        CmdLCD(0x01); /* Clear LCD on each menu screen draw */
        delay_ms(10);
        StrLCD((u8 *)"--CONFIG MENU--");
        CmdLCD(0xC0);

        if (main_index == 0)      StrLCD((u8 *)"1.Set RTC Time  ");
        else if (main_index == 1) StrLCD((u8 *)"2.Set RTC Date  ");
        else if (main_index == 2) StrLCD((u8 *)"3.Set Light ON  ");
        else if (main_index == 3) StrLCD((u8 *)"4.Set Light OFF ");
        else if (main_index == 4) StrLCD((u8 *)"5.Set LDR Thresh");
        else if (main_index == 5) StrLCD((u8 *)"6.Exit Menu     ");

        delay_ms(200);
        key = KeyScan();

        if (key == '+') {
            main_index++;
            if (main_index > 5) main_index = 0; /* Wrap from item 6 back to item 1 */
        }
        else if (key == '-') {
            if (main_index == 0) main_index = 5; /* Wrap from item 1 to item 6 */
            else main_index--;
        }
        else if (key == '=') {
            if (main_index == 0) {
                RTC_Time_Submenu();
            }
            else if (main_index == 1) {
                RTC_Date_Submenu();
            }
            else if (main_index == 2) {
                Set_Light_on_Submenu();
            }
            else if (main_index == 3) {
                Set_Light_Off_Submenu();
            }
            else if (main_index == 4) {
                u32 th = ldr_threshold;
                if (Edit_Value_LCD("LDR Thresh(0-1023):", &th, 0, 1023)) ldr_threshold = (u16)th;
            }
            else if (main_index == 5) {
                CmdLCD(0x01); /* Clear menu text before returning to main display loop */
                delay_ms(10);
                break;
            }
        }
    }
}

