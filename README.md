<div align="center">

# 💡 Adaptive Street Light Control System

**A smart, schedule-aware street light controller built on the LPC2148 (ARM7) microcontroller**

![MCU](https://img.shields.io/badge/MCU-LPC2148-blue)
![Language](https://img.shields.io/badge/Language-Embedded%20C-orange)
![IDE](https://img.shields.io/badge/IDE-Keil%20uVision-green)
![Flash](https://img.shields.io/badge/Flash-Flash%20Magic-lightgrey)
![License](https://img.shields.io/badge/License-MIT-yellow)

<!-- Replace with your own project photo, saved as docs/project.jpg -->
<img src="docs/project.jpg" alt="Project hardware" width="600"/>

</div>

---

## 📌 Overview

Most street lights burn all night, wasting power. This project switches the light **ON only when it is both inside the scheduled time window and dark enough**, using the on-chip RTC and an LDR.
Everything can be changed at run time from a **4x4 keypad menu**, with no re-flashing needed.

## ✨ Features

- ⏰ **RTC-based schedule** with overnight support (for example ON 18:00 to OFF 06:00)
- 🌙 **LDR ambient light sensing** (10-bit ADC) with an adjustable threshold
- 🖥️ **16x2 LCD** with two alternating screens: time/day/date and time/LDR/light status
- 💡 **Custom bulb icon** stored in LCD CGRAM
- ⌨️ **Keypad configuration menu**: set RTC time, date, ON time, OFF time and LDR threshold
- 🔘 **Interrupt-driven menu entry** using a push button on EINT3
- 🧩 **Modular code**: separate drivers for LCD, keypad, ADC, RTC, LDR, delay and interrupts

## 🧠 How it works

```mermaid
flowchart TD
    A[Power ON / Reset] --> B[System_Init]
    B --> C{Menu button pressed?}
    C -- Yes --> D[Enter Config Menu]
    D --> E[Read RTC]
    C -- No --> E
    E --> F[Read LDR via ADC]
    F --> G{Inside ON-OFF time window?}
    G -- No --> H[Light OFF]
    G -- Yes --> I{LDR value below threshold?}
    I -- Yes --> J[Light ON]
    I -- No --> H
    H --> K[Update LCD]
    J --> K
    K --> C
```

### Decision rule

```text
Light ON  =  (current time is inside the schedule window)  AND  (LDR reading < threshold)
Light OFF =  otherwise
```

## 🔧 Hardware

| Component | Details |
|---|---|
| Microcontroller | LPC2148 (ARM7TDMI-S), 12 MHz crystal, PCLK 15 MHz |
| Display | 16x2 character LCD (8-bit mode) |
| Input | 4x4 matrix keypad and one push button |
| Sensor | LDR with voltage divider |
| Output | LED or relay driver on P0.23 |

## 📍 Pin connections

| Function | LPC2148 pins |
|---|---|
| LCD data D0-D7 | P0.8 - P0.15 |
| LCD RS / RW / EN | P0.16 / P0.17 / P0.18 |
| Keypad rows | P1.16 - P1.19 |
| Keypad columns | P1.20 - P1.23 |
| Street light output | P0.23 |
| LDR input (AD0.1) | P0.28 |
| Menu button (EINT3) | P0.30 |

## ⌨️ Keypad controls

| Key | Action |
|---|---|
| `+` / `-` | Move to next / previous menu item |
| `=` | Select or save |
| `A` | Back or cancel |
| `C` | Clear entered value |
| `0-9` | Enter numbers |

## 📋 Configuration menu

```
CONFIG MENU
├── 1. Set RTC Time    (hour, minute, second)
├── 2. Set RTC Date    (date, month, year, day of week)
├── 3. Set Light ON    (hour, minute)
├── 4. Set Light OFF   (hour, minute)
├── 5. Set LDR Thresh  (0 - 1023)
└── 6. Exit Menu
```

**Default settings:** ON 18:00, OFF 06:00, LDR threshold 250.

## 📸 Demo

<!-- Add your own pictures to docs/ and update the file names -->
| LCD: time and date | LCD: LDR and light status | Config menu |
|---|---|---|
| ![](docs/lcd_time.jpg) | ![](docs/lcd_ldr.jpg) | ![](docs/menu.jpg) |

🎥 **Demo video:** _add your YouTube link here_

## 📁 Project structure

```
Adaptive-Street-Light-LPC2148/
├── src/        Source files: main, lcd, kpm, adc, ldr, rtc, eint, menu, delay, Startup.s
├── inc/        Header files
├── keil/       Keil uVision project and ready-to-flash HEX file
├── docs/       Photos, circuit diagram, demo
├── .gitignore
└── README.md
```

## 🚀 Build and flash

1. Install **Keil uVision** (ARM toolchain).
2. Open `keil/street_light.uvproj`.
3. Press **F7** to build. This creates `street_light.hex`.
4. Open **Flash Magic**, select LPC2148 and your COM port, load the HEX file and click **Start**.

Or skip the build and flash the HEX file already included in `keil/`.

## 🛠️ Tools used

Keil uVision, Flash Magic, Embedded C, Proteus (simulation, optional)

## 🔮 Future improvements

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
