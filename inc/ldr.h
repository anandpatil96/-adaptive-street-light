/*
 * File:    ldr.h
 * Purpose: Public declarations and shared threshold symbol for the LDR sensor module.
 */

#ifndef LDR_H /* Include guard to prevent duplicate declarations */
#define LDR_H

#include "types.h" /* Provides u16 and f32 types */

extern u16 ldr_threshold; /* Shared light threshold used for street light switching decision */

void Init_LDR(void);                 /* Initializes ADC, custom bulb glyph, and light pin direction */
void Read_LDR(u16 *dVal, f32 *eAR);  /* Reads raw 10-bit count and voltage from AD0.1 */
void Display_LDR(void);              /* Updates LCD Line 2 with LDR reading, bulb icon, and ON/OFF status */

#endif /* LDR_H */

