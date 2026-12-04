/*
 * File:    eint.c
 * Purpose: External Interrupt 3 (EINT3 on P0.30) driver to trigger the configuration menu.
 */

#include <LPC21xx.h> /* Provides VIC, PINSEL1, and EXTINT/EXTMODE/EXTPOLAR register definitions */
#include "types.h"   /* Provides u8 data type */
#include "eint.h"    /* Declares Init_EINT3 and shared menu_flag */

/* Flag checked in main() to enter the configuration menu outside ISR context */
volatile u8 menu_flag = 0; /* volatile prevents compiler optimization since EINT3_ISR modifies it asynchronously */

/* Interrupt Service Routine for EINT3 (VIC Channel 17) */
void EINT3_ISR(void) __irq
{
    menu_flag = 1;       /* Request menu entry so LCD/keypad UI runs cleanly in main(), not inside an ISR */

    EXTINT |= (1 << 3);  /* Clear EINT3 pending flag (write-1-to-clear) so the interrupt does not re-trigger */

    VICVectAddr = 0;     /* Dummy write to VICVectAddr to acknowledge end-of-interrupt to the VIC */
}

void Init_EINT3(void)
{
    /* 1. Select EINT3 alternate function on P0.30 (PINSEL1 bits [29:28] = 10) */
    PINSEL1 = (PINSEL1 & ~(3 << 28)) | (2 << 28); /* Clear bits 29:28 first, then set '10' for EINT3 */

    /* 2. Configure EINT3 as edge-sensitive (EXTMODE bit 3 = 1) */
    EXTMODE |= (1 << 3);  /* Edge mode prevents repeated triggers while a push-button is held down */

    /* 3. Configure EINT3 for falling-edge polarity (EXTPOLAR bit 3 = 0) */
    EXTPOLAR &= ~(1 << 3); /* Trigger on high-to-low transition matching an active-low key/switch press */

    /* 4. Clear any leftover pending interrupt flag before enabling VIC routing */
    EXTINT |= (1 << 3);  /* Prevents a stale pre-existing flag from firing immediately when VIC is enabled */

    /* 5. Wire EINT3 (Channel 17) into the Vectored Interrupt Controller (VIC) */
    VICIntSelect &= ~(1 << 17);              /* Assign channel 17 to IRQ (standard interrupt) rather than FIQ */
    VICVectAddr2 = (unsigned long)EINT3_ISR; /* Register EINT3_ISR address in vectored slot 2 */
    VICVectCntl2 = (1 << 5) | 17;            /* Enable slot 2 (bit 5 = 1) and bind it to source 17 (EINT3) */
    VICIntEnable |= (1 << 17);               /* Enable EINT3 interrupt line in the VIC */
}
