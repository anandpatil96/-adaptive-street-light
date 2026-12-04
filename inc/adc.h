/*
 * File:    adc.h
 * Purpose: Public function declarations for the ADC driver module.
 */

#include "types.h" /* Provides u8, u16, and f32 type definitions used in function prototypes */

void Init_ADC(void);                    /* Initializes pin muxing, power, and clock for ADC0 */
void Read_ADC(u8 chNo, u16 *dVal, f32 *eAR); /* Starts conversion on chNo and returns 10-bit count & voltage */

