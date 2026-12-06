/*
 * File:    adc.c
 * Project: Adaptive Street Light Control (LPC2148)
 * Purpose: Initializes ADC0 on channel AD0.1 (P0.28) and performs polled 10-bit conversions.
 */

#include "types.h"       /* Custom fixed-width types (u8, u16, u32, f32) for deterministic data widths */
#include <LPC214x.h>     /* LPC2148 Special Function Registers (PINSEL1, AD0CR, AD0GDR) */
#include "adc_defines.h" /* Clock prescaler and bit-field macros to keep register writes readable */
#include "delay.h"       /* Delay prototypes included for timing support across peripheral modules */

void Init_ADC(void)
{
    /* Route P0.28 to AD0.1 by setting PINSEL1 bits [25:24] = 01 */
    PINSEL1 &= ~(3 << 24); /* Clear bits 25:24 first so stale alternate-function bits cannot linger */
    PINSEL1 |=  (1 << 24); /* Set bit 24 to select function '01' (AD0.1) on pin P0.28 */

    /* Power up the ADC and configure its conversion clock divider */
    AD0CR = (1 << PDN_BIT) | (CLKDIV_VAL << CLKDIV_BITS); /* Set PDN=1 to power ADC0 and load prescaler so ADC_CLK stays <= 4.5 MHz */
}

void Read_ADC(u8 chNo, u16 *dVal, f32 *eAR)
{
    u32 adcdata;         /* Local register copy so DONE flag and 10-bit result are read from the same snapshot */
    u32 timeout = 50000; /* Guard counter so a stalled conversion cannot hang the main/LCD loop */

    /* Select channel, keep ADC powered, load clock divider, and start conversion immediately (START = 001) */
    AD0CR = (1 << chNo) | (1 << PDN_BIT) | (1 << ADC_CONV_START_BIT) | (CLKDIV_VAL << CLKDIV_BITS);

    /* Poll AD0GDR until bit 31 (DONE) goes high or timeout expires */
    while (((adcdata = AD0GDR) & (1UL << DONE_BIT)) == 0 && timeout > 0) {
        timeout--;       /* Decrement timeout each poll cycle to bound worst-case wait time */
    }

    /* Extract 10-bit digital output from bits [15:6] if conversion completed in time */
    if (timeout > 0) {
        *dVal = (adcdata >> DIGITAL_DATA_BITS) & 1023; /* Shift right by 6 and mask with 0x3FF (1023) to get 0..1023 */
    } else {
        *dVal = 0;       /* Safe fallback value if conversion timed out */
    }

    /* Convert raw 10-bit count into equivalent analog voltage (0.0V to 3.3V reference) */
    *eAR = *dVal * (3.3 / 1023.0); /* Linearly scale digital count against 3.3V reference over 1023 steps */
}


