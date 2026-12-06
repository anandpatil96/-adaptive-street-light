/*
 * File:    adc_defines.h
 * Purpose: Clock calculation constants, bit offsets, and pin-function masks for LPC2148 ADC.
 */

#define FOSC 12000000    /* External crystal frequency (12 MHz) */
#define CCLK (FOSC*5)    /* CPU clock (60 MHz) assuming 5x PLL multiplication */
#define PCLK (CCLK/4)    /* Peripheral clock (15 MHz) with default /4 APB divider */
#define ADC_CLK 3000000  /* Target ADC clock (3 MHz), safely within LPC2148's 4.5 MHz maximum */

/* AD0CR bit-field definitions */
#define CLKDIV_BITS        8                    /* Bit offset of 8-bit clock divider field (bits 15:8) in AD0CR */
#define PDN_BIT            21                   /* Power-down bit in AD0CR (1 = ADC operational, 0 = powered down) */
#define ADC_CONV_START_BIT 24                   /* Start-conversion field base bit (bits 26:24; 001 triggers now) */
#define CLKDIV_VAL         ((PCLK/ADC_CLK)-1)   /* Prescaler value (15MHz/3MHz - 1 = 4) for 3 MHz ADC clock */

/* AD0GDR / ADDR bit-field definitions */
#define DIGITAL_DATA_BITS  6                    /* Bit offset of 10-bit conversion result (bits 15:6) */
#define DONE_BIT           31                   /* Bit 31 set to 1 by hardware when conversion finishes */

/* PINSEL1 channel function masks */
#define AIN0_FUNC 0x00400000 /* Selects AD0.0 on P0.27 */
#define AIN1_FUNC 0x01000000 /* Selects AD0.1 on P0.28 */
#define AIN2_FUNC 0x04000000 /* Selects AD0.2 on P0.29 */
#define AIN3_FUNC 0x10000000 /* Selects AD0.3 on P0.30 */

