/*
 * File:    menu.h
 * Purpose: Header guard and public entry declaration for the configuration menu.
 */

#ifndef MENU_H /* Guard against repeated inclusion of menu.h */
#define MENU_H

#include "types.h" /* Provides u8 typedef */

extern volatile u8 menu_flag; /* Shared interrupt flag set in EINT3_ISR and cleared in main.c */

void Enter_Config_Menu(void); /* Launches interactive configuration menu on LCD + keypad */

#endif /* MENU_H */

