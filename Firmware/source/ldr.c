/*
 * File:    ldr.c
 * Purpose: LDR ambient light reading via AD0.1 (P0.28), CGRAM bulb icon, and LCD status display.
 */

#include <LPC21xx.h>     /* Provides IODIR0 and IO0PIN for street light pin status inspection */
#include "types.h"       /* Provides u8, u16, and f32 types */
#include "lcd.h"         /* Provides CmdLCD, StrLCD, U32LCD, and CharLCD */
#include "lcd_defines.h" /* Provides LCD address/control macros */
#include "adc.h"         /* Provides Init_ADC and Read_ADC */
#include "ldr.h"         /* Declares LDR functions and shared ldr_threshold */

#define STREET_LIGHT_PIN 23 /* Street light output pin P0.23 */

extern u16 ldr_threshold; /* Global light threshold defined in main.c and edited in menu.c */

/* 5x8 pixel bitmap for custom bulb symbol stored at CGRAM slot 0 */
const u8 bulb_char[8] = {
    0x0E, /*   ###   - Top of bulb */
    0x1E, /*  ####   - Upper bulb body */
    0x15, /*  # # #  - Bulb filament/glass detail */
    0x11, /*  #   #  - Lower bulb contour */
    0x0F, /*   ####  - Taper toward base */
    0x0E, /*   ###   - Neck */
    0x1F, /*  #####  - Screw base top */
    0x04  /*    #    - Base contact */
};

void Init_Custom_Character(void)
{
    int i;
    CmdLCD(0x40);                 /* Select CGRAM address 0 (custom character index 0x00) */
    for (i = 0; i < 8; i++) {
        CharLCD(bulb_char[i]);    /* Write each of the 8 vertical row bytes into CGRAM slot 0 */
    }
    CmdLCD(0x80);                 /* Return cursor to DDRAM start so normal text writes work */
}

void Init_LDR(void)
{
    Init_ADC();                   /* Initialize ADC0 and configure P0.28 as AD0.1 */
    Init_Custom_Character();      /* Load bulb icon bitmap into LCD CGRAM slot 0 */

    IODIR0 |= (1 << STREET_LIGHT_PIN); /* Configure P0.23 as output so pin state can be driven/read */
}

void Read_LDR(u16 *dVal, f32 *eAR)
{
    Read_ADC(1, dVal, eAR);       /* Read ADC Channel 1 (AD0.1 on P0.28) into *dVal and *eAR */
}

void Display_LDR(void)
{
    u16 dVal;                     /* Raw 10-bit ADC count (0..1023) from LDR divider */
    f32 voltage;                  /* Converted analog voltage (0.0V..3.3V) */

    Read_LDR(&dVal, &voltage);    /* Sample latest LDR illumination value */

    CmdLCD(0xC0);                 /* Move to start of LCD Line 2 */
    StrLCD("                ");   /* Clear all 16 columns of Line 2 to remove leftover characters */

    CmdLCD(0xC0 + 0);              /* Position at Line 2, Column 0 */
    StrLCD("LDR:");               /* Print label for LDR digital reading */
    U32LCD(dVal);                 /* Print numeric LDR ADC value */

    CmdLCD(0xC0 + 11);             /* Move to Line 2, Column 11 for custom bulb icon */
    CharLCD(0x00);                /* Render CGRAM character 0 (bulb icon) */

    CmdLCD(0xC0 + 12);             /* Position at Line 2, Column 12 for light state text */
    /* Reflect actual P0.23 output level driven by main.c control logic */
    if ((IO0PIN & (1 << STREET_LIGHT_PIN)) != 0) {
        StrLCD(" ON ");           /* Display ON when P0.23 is high */
    } else {
        StrLCD(" OFF");           /* Display OFF when P0.23 is low */
    }
}

