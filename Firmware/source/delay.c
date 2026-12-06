/*
 * File:    delay.c
 * Purpose: Software busy-wait delay routines for microsecond, millisecond, and second intervals.
 */

#include "delay.h" /* Includes delay function prototypes and u32 type definition */

void delay_us(u32 dlyUS)
{
    for(dlyUS*=12; dlyUS>0; dlyUS--); /* Multiply by 12 and spin-decrement to approximate a microsecond delay */
}

void delay_ms(u32 dlyMS)
{
    for(dlyMS*=12000; dlyMS>0; dlyMS--); /* Multiply by 12,000 and spin-decrement to approximate a millisecond delay */
}

void delay_s(u32 dlyS)
{
    for(dlyS*=12000000; dlyS>0; dlyS--); /* Multiply by 12,000,000 and spin-decrement to approximate a second delay */
	
}
