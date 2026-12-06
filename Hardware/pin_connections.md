# Adaptive Streetlight Automation System: Pin Connections

| S.No | Module | Signal | LPC2148 pin | Direction | Description |
|---|---|---|---|---|---|
| 1 | LCD 16x2 | D0 | P0.8 | Output | LCD data bit 0 |
| 2 | LCD 16x2 | D1 | P0.9 | Output | LCD data bit 1 |
| 3 | LCD 16x2 | D2 | P0.10 | Output | LCD data bit 2 |
| 4 | LCD 16x2 | D3 | P0.11 | Output | LCD data bit 3 |
| 5 | LCD 16x2 | D4 | P0.12 | Output | LCD data bit 4 |
| 6 | LCD 16x2 | D5 | P0.13 | Output | LCD data bit 5 |
| 7 | LCD 16x2 | D6 | P0.14 | Output | LCD data bit 6 |
| 8 | LCD 16x2 | D7 | P0.15 | Output | LCD data bit 7 |
| 9 | LCD 16x2 | RS | P0.16 | Output | Register select (0 = command, 1 = data) |
| 10 | LCD 16x2 | RW | P0.17 | Output | Read/write select (held low for write) |
| 11 | LCD 16x2 | EN | P0.18 | Output | Enable strobe |
| 12 | 4x4 keypad | Row 0 | P1.16 | Output | Keypad row line |
| 13 | 4x4 keypad | Row 1 | P1.17 | Output | Keypad row line |
| 14 | 4x4 keypad | Row 2 | P1.18 | Output | Keypad row line |
| 15 | 4x4 keypad | Row 3 | P1.19 | Output | Keypad row line |
| 16 | 4x4 keypad | Column 0 | P1.20 | Input | Keypad column line |
| 17 | 4x4 keypad | Column 1 | P1.21 | Input | Keypad column line |
| 18 | 4x4 keypad | Column 2 | P1.22 | Input | Keypad column line |
| 19 | 4x4 keypad | Column 3 | P1.23 | Input | Keypad column line |
| 20 | LDR | Analog output | P0.28 (AD0.1) | Input (ADC) | Ambient light level, 10-bit conversion |
| 21 | Push button | Menu trigger | P0.30 (EINT3) | Input (interrupt) | Falling-edge interrupt that opens the config menu |
| 22 | Street light | LED / relay control | P0.23 | Output | High = light ON, low = light OFF |
| 23 | Clock | 12 MHz crystal | XTAL1, XTAL2 | n/a | Main microcontroller clock |
| 24 | Clock | 32.768 kHz crystal | RTCX1, RTCX2 | n/a | RTC clock source |

## Note

Pin assignments are taken from the firmware source (`lcd_defines.h`, `kpm_defines.h`, `ldr.c`, `eint.c` and `main.c`). LPC2138 is used only for the Proteus simulation, while the firmware targets LPC2148. Verify the connections against the physical development kit and the simulation schematic.
