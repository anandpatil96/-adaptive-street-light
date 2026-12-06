# Adaptive Streetlight Automation System: Hardware Component List

| S.No | Category | Component | Purpose | Used in |
|---|---|---|---|---|
| 1 | Microcontroller | LPC2138 | Microcontroller used in the Proteus simulation | Simulation |
| 2 | Microcontroller | LPC2148 | Actual microcontroller targeted by the embedded firmware | Hardware |
| 3 | Display | LCD LM016L (16x2) | Displays RTC information and system status | Simulation and hardware |
| 4 | Input device | 4x4 matrix keypad | User input and RTC menu operations | Simulation and hardware |
| 5 | Input device | LDR (Light Dependent Resistor) | Detects ambient light intensity | Simulation and hardware |
| 6 | Input device | Push button | Triggers the external interrupt input | Simulation and hardware |
| 7 | Output device | Red LED | Represents the streetlight output in the simulation | Simulation |
| 8 | Clock | 12 MHz crystal | Main microcontroller clock source | Simulation and hardware |
| 9 | Clock | 32.768 kHz crystal | RTC clock source | Simulation and hardware |
| 10 | Passive | Resistors | Pull-up and current-limiting functions | Simulation and hardware |

## Note

LPC2138 is used only for the Proteus simulation. The firmware is developed for LPC2148. The actual hardware component list and connections should be verified against the physical development kit.
