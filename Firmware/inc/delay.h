/*
 * File:    delay.h
 * Purpose: Public declarations for blocking software delay functions.
 */

#include "types.h" /* Provides u32 type for delay duration arguments */

void delay_s(u32 dly_S);   /* Delays execution for approximately dly_S seconds */
void delay_ms(u32 dlyMS);  /* Delays execution for approximately dlyMS milliseconds */
void delay_us(u32 dlyUS);  /* Delays execution for approximately dlyUS microseconds */
