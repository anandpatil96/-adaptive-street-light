/*
 * File:    kpm.c
 * Purpose: 4x4 matrix keypad scanning and numeric keypad entry helpers on Port 1.
 */

#include <LPC21xx.h>     /* Provides Port 1 direction and pin registers (IODIR1, IOPIN1) */
#include "types.h"       /* Provides u8 and u32 types */
#include "defines.h"     /* Provides WRITENIBBLE, READNIBBLE, and READBIT macros */
#include "kpm_defines.h" /* Defines ROW0..ROW3 (P1.16..P1.19) and COL0..COL3 (P1.20..P1.23) */
#include "lcd.h"         /* Provides CmdLCD and U32LCD for live numeric display while typing */
#include "lcd_defines.h" /* Provides LCD cursor and clear macros (GOTO_LINE2_POS0, CLEAR_LCD) */

/*
u8 kpmLUT[4][4]=
{
        {0,1,2,3},
        {4,5,6,7},
        {8,9,10,11},
        {12,13,14,15}
};
*/ /* Alternative numeric index map kept commented for reference */

/* Lookup table mapping physical (row, col) intersections to character keys */
u8 kpmLUT[4][4]=
{
        {'1','2','3','+'}, /* Row 0 keys */
        {'4','5','6','-'}, /* Row 1 keys */
        {'7','8','9','C'}, /* Row 2 keys */
        {'A','0','=','/'}  /* Row 3 keys */
};

void InitKPM(void)
{
    /* Configure row lines (P1.16..P1.19) as outputs; column lines (P1.20..P1.23) default to inputs */
    WRITENIBBLE(IODIR1,ROW0,15); /* Set lower 4 bits of row nibble to 1 (output); all rows start grounded */
}

u8 ColScan(void)
{
    u8 t;
    /* Returns 0 if any column line is pulled low (< 0xF), or 1 if all four columns remain high (0xF) */
    t=(READNIBBLE(IOPIN1,COL0)<15)?0:1;
    return t;
}

u8 RowCheck(void)
{
    u8 r;
    for(r=0;r<4;r++)
    {
        /* Pull one row low at a time while keeping the other three rows high */
        WRITENIBBLE(IOPIN1,ROW0,~(1<<r));
        if(!ColScan()) /* If a column goes low, the pressed key belongs to row r */
            break;     /* Stop scanning once the active row is found */
    }
    /* Restore all four row lines to logic low so future key presses can be detected */
    WRITENIBBLE(IOPIN1,ROW0,0);
    return r;
}

u8 ColCheck(void)
{
    u8 c;
    for(c=0;c<4;c++)
    {
        if(READBIT(IOPIN1,COL0+c)==0) /* Check each column pin (P1.20 + c) for logic 0 */
            break;                  /* Stop at the first column pulled low */
    }
    return c;
}

u8 KeyScan(void)
{
    u8 r,c,keyV;

    while(ColScan()); /* Block until a key press pulls at least one column line low */

    r=RowCheck();     /* Identify which row (0..3) is connected to the pressed key */
    c=ColCheck();     /* Identify which column (0..3) was pulled low */
    keyV=kpmLUT[r][c];/* Look up the character corresponding to (r, c) */

    return keyV;
}

u32 ReadNum(void)
{
    u32 keyV,sum=0; /* sum accumulates multi-digit decimal input starting from 0 */

    while(1)
    {
        keyV=KeyScan(); /* Wait for and fetch next key */
        if((keyV>='0') && (keyV<='9'))
        {
            sum=(sum*10)+(keyV-'0');  /* Shift previous digits left by 10 and append new digit */
            CmdLCD(GOTO_LINE2_POS0);   /* Position cursor at start of LCD line 2 */
            U32LCD(sum);               /* Show updated multi-digit number on LCD */
            while(ColScan()==0);       /* Wait for key release to avoid duplicate reads from one press */
        }
        else
        {
            if(keyV=='C')              /* 'C' clears the LCD before exiting numeric entry */
            {
                CmdLCD(CLEAR_LCD);
            }
            while(ColScan()==0);       /* Wait until non-digit key is released */
            break;                     /* Finish numeric input and return accumulated value */
        }
    }
    return sum;
}

void ReadNum2(u32 *num,u8 *lastKey)
{
    while(1)
    {
        *lastKey=KeyScan(); /* Store scanned key in caller's *lastKey variable */
        if((*lastKey>='0') && (*lastKey<='9'))
        {
            *num=(*num * 10)+(*lastKey-'0'); /* Append digit to caller's running *num value */
            CmdLCD(GOTO_LINE2_POS0);        /* Move cursor to line 2 column 0 */
            U32LCD(*num);                    /* Display updated number on LCD */
            while(ColScan()==0);            /* Wait for key release before scanning next digit */
        }
        else
        {
            if(*lastKey=='C')               /* Clear LCD if 'C' terminated entry */
            {
                CmdLCD(CLEAR_LCD);
            }
            while(ColScan()==0);            /* Wait for terminating key release */
            break;                          /* Return control so caller can check *lastKey and *num */
        }
    }
}
