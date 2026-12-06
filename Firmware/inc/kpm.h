/*
 * File:    kpm.h
 * Purpose: Public declarations for matrix keypad scanning and numeric input functions.
 */

#include "types.h" /* Provides u8 and u32 types used in prototypes */

void InitKPM(void);          /* Configures keypad row/column pin directions on Port 1 */
u8   ColScan(void);          /* Checks if any column line is active low (0 = pressed, 1 = idle) */
u8   RowCheck(void);         /* Scans rows 0..3 to find which row contains the pressed key */
u8   ColCheck(void);         /* Scans columns 0..3 to find which column is pulled low */
u8   KeyScan(void);          /* Waits for a key press and returns its ASCII character from kpmLUT */
u32  ReadNum(void);          /* Reads multi-digit number until a non-digit key and returns it */
void ReadNum2(u32 *,u8 *);   /* Accumulates digits into *num and passes terminating key via *lastKey */
