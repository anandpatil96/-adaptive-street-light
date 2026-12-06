/*
 * File:    lcd.h
 * Purpose: Public function prototypes for the character LCD driver module.
 */

#include "types.h" /* Provides u8, s32, u32, and f32 type definitions */

void WriteLCD(u8 byte);                /* Low-level write helper for commands and character data */
void CmdLCD(u8 cmd);                   /* Sends an HD44780 command byte with RS low */
void InitLCD(void);                    /* Initializes GPIO pins and 8-bit 2-line LCD mode */
void CharLCD(u8 asciiVal);             /* Writes a single ASCII character or CGRAM glyph index */
void StrLCD(u8 *);                     /* Writes a null-terminated string to the LCD */
void U32LCD(u32);                      /* Displays an unsigned 32-bit decimal integer */
void S32LCD(s32);                      /* Displays a signed 32-bit decimal integer */
void F32LCD(f32, u8 nDP);              /* Displays a floating-point number with nDP decimal places */
void BuildCGRAM(const u8 *p, u8 nBytes);/* Loads custom glyph bitmaps into LCD CGRAM */

