/*
 * File:    defines.h
 * Purpose: Reusable bit, nibble, and byte manipulation macros for hardware registers.
 */

/* Clears 8 bits starting at STARTBIT and writes BYTE into that field */
#define WRITEBYTE(WORD, STARTBIT, BYTE) \
        (WORD) = (((WORD) & ~(0xFF << (STARTBIT))) | \
                  ((BYTE) << (STARTBIT)))

/* Reads a single BIT (0..31) from WORD and normalizes the result to 0 or 1 */
#define READBIT(WORD, BIT) \
        (((WORD) >> (BIT)) & 1)

/* Clears 4 bits starting at STARTBIT and writes the lower 4 bits of NIBBLE */
#define WRITENIBBLE(WORD, STARTBIT, NIBBLE) \
        (WORD) = (((WORD) & ~(0xF << (STARTBIT))) | \
                  (((NIBBLE) & 0xF) << (STARTBIT)))

/* Extracts a 4-bit nibble starting at STARTBIT into bits [3:0] */
#define READNIBBLE(WORD, STARTBIT) \
        (((WORD) >> (STARTBIT)) & 0xF)

/* Add additional register/bit macros here as needed for future modules */

