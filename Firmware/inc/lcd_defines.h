/*
 * File:    lcd_defines.h
 * Purpose: HD44780 instruction macros and Port 0 LCD pin assignments.
 */

/* HD44780 command codes */
#define CLEAR_LCD            0x01 /* Clears display and resets DDRAM address counter to 0 */
#define RET_CUR_HOME         0x02 /* Returns cursor to home position without clearing DDRAM */
#define SHIFT_CUR_RIGHT      0x06 /* Entry mode: cursor moves right on each character write */
#define SHIFT_CUR_LEFT       0x07 /* Entry mode: cursor moves left on each character write */
#define DSP_OFF              0x08 /* Turns display OFF while retaining DDRAM contents */
#define DSP_ON_CUR_OFF       0x0C /* Turns display ON with cursor hidden */
#define DSP_ON_CUR_ON        0x0E /* Turns display ON with steady underline cursor */
#define DSP_ON_CUR_BLINK     0x0F /* Turns display ON with blinking block cursor */
#define SHIFT_DISP_LEFT      0x10 /* Shifts entire visible display left by one character */
#define SHIFT_DISP_RIGHT     0x14 /* Shifts entire visible display right by one character */
#define MODE_8BIT_1LINE      0x30 /* 8-bit interface, 1 line, 5x8 dots */
#define MODE_4BIT_1LINE      0x20 /* 4-bit interface, 1 line, 5x8 dots */
#define MODE_8BIT_2LINE      0x38 /* 8-bit interface, 2 lines, 5x8 dots */
#define MODE_4BIT_2LINE      0x28 /* 4-bit interface, 2 lines, 5x8 dots */
#define GOTO_LINE1_POS0      0x80 /* Sets DDRAM address to Line 1, Column 0 */
#define GOTO_LINE2_POS0      0xC0 /* Sets DDRAM address to Line 2, Column 0 */
#define GOTO_LINE3_POS0      0x94 /* Sets DDRAM address to Line 3, Column 0 (for larger displays) */
#define GOTO_LINE4_POS0      0xD4 /* Sets DDRAM address to Line 4, Column 0 (for larger displays) */
#define GOTO_CGRAM_START     0x40 /* Sets address counter to start of CGRAM (character 0, row 0) */

/* Port 0 LCD pin mappings */
#define LCD_DATA 8  /* 8-bit data bus D0..D7 mapped to P0.8..P0.15 */
#define LCD_RS   16 /* Register Select pin (0 = command, 1 = data) on P0.16 */
#define LCD_RW   17 /* Read/Write pin (0 = write, 1 = read) on P0.17 */
#define LCD_EN   18 /* Enable strobe pin on P0.18 */
