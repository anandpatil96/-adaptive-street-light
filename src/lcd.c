/*
 * File:    lcd.c
 * Purpose: 8-bit HD44780 character LCD driver (commands, characters, numbers, and CGRAM).
 */

#include <LPC21xx.h>     /* Provides Port 0 GPIO registers (IODIR0, IOPIN0, IOSET0, IOCLR0) */
#include "lcd_defines.h" /* Provides HD44780 commands and LCD control/data pin bit definitions */
#include "defines.h"     /* Provides WRITEBYTE macro for writing the 8-bit data bus cleanly */
#include "types.h"       /* Provides fixed-width types (u8, s8, s32, u32, f32) */
#include "delay.h"       /* Provides blocking microsecond and millisecond delay routines */

void WriteLCD(u8 byte)
{
    IOCLR0 = 1 << LCD_RW;               /* Select write mode (RW = 0) so data flows from MCU to LCD */
    WRITEBYTE(IOPIN0, LCD_DATA, byte);  /* Place 8-bit byte onto P0.8..P0.15 data pins */
    IOSET0 = 1 << LCD_EN;               /* Assert Enable (EN = 1) to prepare LCD for latching */
    delay_us(1);                        /* Hold EN high briefly to satisfy HD44780 enable pulse width */
    IOCLR0 = 1 << LCD_EN;               /* De-assert Enable (EN = 0) on falling edge so LCD latches byte */
    delay_ms(2);                        /* Wait 2 ms so slower LCD instructions (like clear/home) finish */
}

void CmdLCD(u8 cmd)
{
    IOCLR0 = 1 << LCD_RS;               /* Select instruction/command register (RS = 0) */
    WriteLCD(cmd);                      /* Send command byte over the 8-bit LCD interface */
}

void InitLCD(void)
{
    /* Configure 8 data pins (P0.8..P0.15) and RS, RW, EN pins as outputs */
    IODIR0 |= (0xFF << LCD_DATA) | (1 << LCD_RS) |
              (1 << LCD_RW) | (1 << LCD_EN);
    delay_ms(15);                       /* Wait >15 ms after VCC power-up for internal LCD reset */
    CmdLCD(0x30);                       /* Function set step 1 per HD44780 initialization sequence */
    delay_ms(4);                        /* Wait >4.1 ms before second initialization command */
    delay_us(100);                      /* Extra margin so timing reliably exceeds minimum spec */
    CmdLCD(0x30);                       /* Function set step 2 */
    delay_us(100);                      /* Wait >100 us before third initialization command */
    CmdLCD(0x30);                       /* Function set step 3 to stabilize 8-bit interface */
    CmdLCD(MODE_8BIT_2LINE);            /* Select 8-bit bus, 2 display lines, and 5x8 font (0x38) */
    CmdLCD(DSP_ON_CUR_OFF);             /* Turn display ON and keep cursor OFF for clean status text */
    CmdLCD(CLEAR_LCD);                  /* Clear DDRAM and return cursor home (0x01) */
    CmdLCD(SHIFT_CUR_RIGHT);            /* Auto-increment cursor right after each written character */
}

void CharLCD(u8 asciiVal)
{
    IOSET0 = 1 << LCD_RS;               /* Select data register (RS = 1) to write character/CGRAM byte */
    WriteLCD(asciiVal);                 /* Clock ASCII or custom character index into LCD */
}

void StrLCD(s8 *s)
{
    while(*s)                           /* Loop until null terminator '\0' is reached */
        CharLCD(*s++);                  /* Print current character and advance pointer to next byte */
}

void U32LCD(u32 n)
{
    s32 i = 0;                          /* Digit buffer index */
    u8 a[10];                           /* Holds up to 10 decimal digits for a 32-bit unsigned integer */
    if(n == 0)
    {
        CharLCD('0');                   /* Handle zero explicitly so '0' is shown instead of blank */
    }
    else
    {
        while(n > 0)
        {
            a[i++] = (n % 10) + 48;     /* Extract least-significant decimal digit and convert to ASCII */
            n /= 10;                    /* Shift number right by one base-10 place */
        }
        for(--i; i >= 0; i--)
        {
            CharLCD(a[i]);              /* Print digits in reverse order so most-significant comes first */
        }
    }
}

void S32LCD(s32 n)
{
    if(n < 0)
    {
        CharLCD('-');                   /* Prefix minus sign for negative signed values */
        n = -n;                         /* Convert magnitude to positive for unsigned digit printing */
    }
    U32LCD(n);                          /* Render unsigned magnitude on LCD */
}

void F32LCD(f32 fn, u8 nDP)
{
    u32 n, i;                           /* Integer part accumulator and fractional-digit loop counter */
    if(fn < 0.0)
    {
        CharLCD('-');                   /* Print leading '-' sign if floating-point value is negative */
        fn = -fn;                       /* Work with positive magnitude for integer and fraction extraction */
    }
    n = fn;                             /* Truncate to integer part */
    U32LCD(n);                          /* Display integer portion before decimal point */
    CharLCD('.');                       /* Print decimal point separator */
    for(i = 0; i < nDP; i++)
    {
        fn = (fn - n) * 10;             /* Isolate fractional remainder and shift next decimal digit into ones place */
        n = fn;                         /* Extract current decimal digit */
        CharLCD(n + 48);                /* Convert digit (0..9) to ASCII and display it */
    }
}

void BuildCGRAM(u8 *p, u8 nBytes)
{
    u32 i;
    CmdLCD(GOTO_CGRAM_START);           /* Point LCD RAM address counter to CGRAM start (0x40) */
    IOCLR0 = 1 << LCD_RW;               /* Ensure write mode is selected */
    IOSET0 = 1 << LCD_RS;               /* Select data register so bytes go into CGRAM rather than commands */
    for(i = 0; i < nBytes; i++)
    {
        WriteLCD(p[i]);                 /* Write each custom 5x8 row pattern byte into CGRAM */
    }
    CmdLCD(GOTO_LINE1_POS0);            /* Return cursor back to DDRAM line 1, position 0 */
}
