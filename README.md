<div align="center">

<img src="Documentation/Adaptive_Streetlight_Banner.png" alt="Adaptive Streetlight Automation System banner" width="100%"/>

![MCU](https://img.shields.io/badge/MCU-LPC2148-blue)
![Language](https://img.shields.io/badge/Language-Embedded%20C-orange)
![IDE](https://img.shields.io/badge/IDE-Keil%20uVision-green)
![Flash](https://img.shields.io/badge/Flash-Flash%20Magic-lightgrey)
![Simulation](https://img.shields.io/badge/Simulation-Proteus-purple)
![License](https://img.shields.io/badge/License-MIT-yellow)

**A schedule-aware, light-sensing street light controller built on the LPC2148 (ARM7TDMI-S) microcontroller**

</div>

---

## 📑 Table of Contents

- [Overview](#-overview)
- [Features](#-features)
- [System Architecture](#-system-architecture)
- [Working Principle](#-working-principle)
- [Hardware Requirements](#-hardware-requirements)
- [Pin Connections](#-pin-connections)
- [Firmware Modules](#-firmware-modules)
- [Keypad Controls and Configuration Menu](#-keypad-controls-and-configuration-menu)
- [Getting Started](#-getting-started)
- [Test Scenarios](#-test-scenarios)
- [Limitations](#-limitations)
- [Troubleshooting](#-troubleshooting)
- [Future Improvements](#-future-improvements)
- [Author](#-author)

## 📌 Overview

Many street lights stay ON all night whether or not they are needed, which wastes energy. This project switches the light **ON only when it is both inside a scheduled time window and dark enough**, using the on-chip Real-Time Clock (RTC) and an LDR read through the 10-bit ADC.

The schedule and the light threshold can be changed at run time from a **4x4 keypad menu** shown on a 16x2 LCD, so the firmware does not need to be re-flashed.

**Objectives**

- Save energy by lighting only when needed
- Combine time-based control (RTC) with ambient-light sensing (LDR)
- Give the user a simple on-device menu to configure everything
- Show a clean, modular embedded C code base

## ✨ Features

- ⏰ **RTC-based schedule** with overnight support (for example ON 18:00 to OFF 06:00)
- 🌙 **LDR ambient light sensing** using the 10-bit ADC with an adjustable threshold
- 🖥️ **16x2 LCD** with two alternating screens: time, day and date, then time, LDR value and light status
- 💡 **Custom bulb icon** stored in LCD CGRAM
- ⌨️ **Keypad configuration menu** to set RTC time, RTC date, light ON time, light OFF time and LDR threshold
- 🔘 **Interrupt-driven menu entry** using a push button on EINT3
- 🧩 **Modular code**: separate drivers for LCD, keypad, ADC, RTC, LDR, delay and interrupts

## 🏗️ System Architecture

<div align="center">
<img src="Documentation/System_Architecture.png" alt="System architecture" width="100%"/>
</div>

|Block|Elements|
|-|-|
|Inputs|LDR (analog), 4x4 keypad (digital), push button (interrupt)|
|LPC2148 peripherals used|ADC, GPIO, RTC, EINT3 with VIC|
|Outputs|16x2 LCD, street light (LED or relay driver)|

## 🧠 Working Principle

1. On power-up the system initialises the LCD, keypad, ADC/LDR, RTC and EINT3 interrupt, and starts with the light OFF.
2. In the main loop, if the menu button was pressed, the configuration menu opens.
3. The RTC time and the LDR reading are read on every loop.
4. The light is switched ON or OFF using the rule below.
5. The LCD alternates between two screens, about 0.5 s each.

### Decision rule

```text
Light ON  =  (current time is inside the schedule window)  AND  (LDR reading < threshold)
Light OFF =  otherwise
```

### Schedule window

Times are compared in minutes since midnight.

- If ON time is later than OFF time (for example 18:00 to 06:00), the window runs overnight: active when the time is at or after ON, or before OFF.
- Otherwise the window is within one day: active when the time is at or after ON and before OFF.

### LCD screens

|Screen|Line 1|Line 2|
|-|-|-|
|Screen 1|Time (HH:MM:SS) and day|Date (DD/MM/YYYY)|
|Screen 2|Time (HH:MM:SS) and day|LDR value, bulb icon, light ON or OFF|

## 🔧 Hardware Requirements

|Component|Purpose|
|-|-|
|LPC2148 (ARM7TDMI-S)|Target microcontroller for the firmware|
|LPC2138|Used as a substitute only in the Proteus simulation|
|16x2 character LCD (LM016L in Proteus)|Displays RTC information and system status|
|4x4 matrix keypad|User input and menu operations|
|LDR with voltage divider|Detects ambient light|
|Push button|Triggers the external interrupt (menu access)|
|LED or relay driver|Street light output|
|12 MHz crystal|Main clock source|
|32.768 kHz crystal|RTC clock source|
|Resistors|Pull-up and current-limiting|

Verify the final connections against your own development kit.

## 📍 Pin Connections

|Function|LPC2148 pins|
|-|-|
|LCD data D0-D7|P0.8 - P0.15|
|LCD RS / RW / EN|P0.16 / P0.17 / P0.18|
|Keypad rows|P1.16 - P1.19|
|Keypad columns|P1.20 - P1.23|
|Street light output|P0.23|
|LDR input (AD0.1)|P0.28|
|Menu button (EINT3)|P0.30|

## 📂 Firmware Modules

|File|Responsibility|
|-|-|
|`main.c`|Main loop, schedule and LDR decision logic, LCD screens|
|`lcd.c` / `lcd.h`|HD44780 16x2 LCD driver (8-bit mode, numbers, custom characters)|
|`kpm.c` / `kpm.h`|4x4 keypad scanning and numeric entry|
|`adc.c` / `adc.h`|ADC0 initialisation and polled 10-bit conversion|
|`ldr.c` / `ldr.h`|LDR reading, bulb icon and LCD status display|
|`rtc.c` / `rtc.h`|RTC set/get and LCD display helpers for time, date and day|
|`eint.c` / `eint.h`|EINT3 interrupt that requests the menu|
|`menu.c` / `menu.h`|Keypad configuration menu|
|`delay.c` / `delay.h`|Software delay routines|
|`types.h`, `defines.h`, `*_defines.h`|Type aliases, macros and pin or command definitions|
|`Startup.s`|ARM startup code|

## ⌨️ Keypad Controls and Configuration Menu

Press the **menu button (P0.30)** to open the menu.

|Key|Action|
|-|-|
|`+` / `-`|Move to next / previous menu item|
|`=`|Select or save|
|`A`|Back or cancel|
|`C`|Reset the value being edited to its minimum|
|`0-9`|Enter numbers|

```
CONFIG MENU
├── 1. Set RTC Time    (hour, minute, second)
├── 2. Set RTC Date    (date, month, year, day of week)
├── 3. Set Light ON    (hour, minute)
├── 4. Set Light OFF   (hour, minute)
├── 5. Set LDR Thresh  (0 - 1023)
└── 6. Exit Menu
```

**Default settings:** ON 18:00, OFF 06:00, LDR threshold 400.

## 🚀 Getting Started

**1. Get the code**

```
git clone https://github.com/anandpatil96/-adaptive-street-light.git
```

**2. Build**

1. Install **Keil uVision** (ARM toolchain).
2. Open `keil/street_light.uvproj`.
3. Press **F7** to build. This creates `street_light.hex`.

**3. Flash**

1. Connect the board to your PC with a USB-to-serial cable.
2. Open **Flash Magic**, select **LPC2148**, your COM port and baud rate.
3. Browse to the HEX file and click **Start**.

A ready-to-flash HEX file is also kept in `keil/`.

**4. Simulate (optional)**

Use Proteus with LPC2138 as the stand-in microcontroller for circuit design and functional checks. The firmware itself targets LPC2148.

## ✅ Test Scenarios

Example with ON 18:00, OFF 06:00 and threshold 400:

|Time|LDR value|Expected light|
|-|-|-|
|19:00|120 (dark)|ON|
|19:00|700 (bright)|OFF|
|23:30|120 (dark)|ON|
|05:30|120 (dark)|ON|
|12:00|120 (dark)|OFF (outside schedule)|
|06:00|120 (dark)|OFF (window ended)|

## ⚠️ Limitations

- Settings changed from the menu are stored in RAM, so ON/OFF times and the threshold return to defaults after a reset or power loss.
- The light logic does not run while the configuration menu is open.
- Delays are software loops, so timing is approximate and depends on compiler optimisation.

## 🛠️ Troubleshooting

|Problem|Check|
|-|-|
|LCD blank or dark|Contrast potentiometer, power, and the RS/RW/EN and data wiring|
|Keypad keys not detected|Row and column wiring, and pull-ups on the column lines|
|Menu does not open|Button wiring on P0.30 and its pull-up|
|Time resets after power-off|Check the 32.768 kHz crystal and backup supply of the RTC|
|Light never turns ON|Current time vs schedule window, and the LDR threshold value|
|Flashing fails|Board in ISP mode, correct COM port and baud rate|

## 🔮 Future Improvements

- Store settings in non-volatile memory so they survive power loss
- Add GSM or IoT monitoring of light status
- Use PWM for dimming instead of simple ON/OFF
- Add fault detection for a failed lamp

## 👤 Author

**Anand Patil**<br>
B.Tech in Electronics and Telecommunication, N K Orchid College of Engineering & Technology, Solapur

📧 anandpatil862004@gmail.com  |  🔗 [LinkedIn](https://www.linkedin.com/in/anand-patil-96k/)

---

<div align="center">⭐ If you found this project useful, please star the repository ⭐</div>
