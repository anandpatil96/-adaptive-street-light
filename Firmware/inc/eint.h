/*
 * File:    eint.h
 * Purpose: Header guard and public interface for EINT3 menu-trigger module.
 */

#ifndef EINT_H /* Guard against multiple inclusion of eint.h in the same translation unit */
#define EINT_H

void Init_EINT3(void);        /* Configures P0.30, edge polarity, and VIC vector for EINT3 */
extern volatile u8 menu_flag; /* Shared flag set in EINT3_ISR and cleared after menu exit in main.c */

#endif /* EINT_H */
