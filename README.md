<div align="center">

# Temperature Monitoring & Climate Control

**An ATmega32 that reads the room temperature from an LM35, shows it on a 16×2 LCD, and switches a heater or an air conditioner to keep the room between 20 °C and 30 °C.**

![C](https://img.shields.io/badge/C-00599C?style=for-the-badge&logo=c&logoColor=white)
![AVR](https://img.shields.io/badge/AVR-ATmega32-B71C1C?style=for-the-badge)
![Proteus](https://img.shields.io/badge/Proteus-simulation-1E88E5?style=for-the-badge)

![Above 30 °C the air conditioner runs](docs/hot-ac-on.png)

</div>

## Overview

Final project of the Embedded Systems course (Faculty of Engineering, Cairo University, spring 2025), built in a team of four. The firmware is bare-metal C for the ATmega32, written in Microchip Studio, and the full circuit is simulated in Proteus.

| Temperature | Heater | Air conditioner | Red LED (PC6) | Blue LED (PC7) |
|---|---|---|---|---|
| ≥ 30 °C | off | **on** | **on** | off |
| 20 – 30 °C | off | off | off | off |
| ≤ 20 °C | **on** | off | off | **on** |

| Cold: heater on | Circuit |
|---|---|
| ![18 °C: heater on, blue LED](docs/cold-heater-on.png) | ![Circuit](docs/circuit.png) |

## How it works

- **ADC**: AVCC reference, ÷64 prescaler, channel 0 (PA0) wired to the LM35's output.
- **Conversion**: `voltage = adc × 5 / 1024`, and because the LM35 outputs 10 mV per °C, `temperature = voltage × 100`.
- **Display**: the reading is printed as `T = 33.2 C` on the second line of a 16×2 LCD driven in 4-bit mode (`lcd.c`: data on PD4–PD7, RS on PD2, EN on PD3).
- **Control**: every 500 ms the firmware compares the reading with the two thresholds and drives the AC (PC0), the heater (PC1) and the two status LEDs.
- **Clock**: 8 MHz crystal with 22 µF load capacitors.

## Repository layout

```
firmware/
├── GccApplication1.atsln          # Microchip Studio solution
└── GccApplication1/
    ├── main.c                     # ADC, conversion, LCD output, heater/AC control
    ├── lcd.c / lcd.h              # 4-bit HD44780 (LM016L) driver
    ├── GccApplication1.cproj
    └── Debug/GccApplication1.hex  # built firmware, ready for Proteus
proteus/temperature-climate-control.pdsprj
docs/                              # simulation screenshots
```

## Run it

1. **Build** (optional, the `.hex` is included): open `firmware/GccApplication1.atsln` in Microchip Studio 7 and build for the ATmega32 at 8 MHz.
2. **Simulate**: open `proteus/temperature-climate-control.pdsprj` in Proteus 8. Double-click the ATmega32, set **Program File** to `firmware/GccApplication1/Debug/GccApplication1.hex` and the clock to 8 MHz, then run.
3. Change the LM35's temperature with its arrows and watch the LCD, the LEDs and the heater/AC motors respond.

## Author

**Mohamed Ayman**, [portfolio](https://www.mohamed-ayman.tech/projects/temperature-monitoring-climate-control), [GitHub](https://github.com/Mohamedd-Ayyman), [LinkedIn](https://linkedin.com/in/mohamed-ayman-8787b0269)
