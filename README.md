# PIC16F877A Embedded Labs

Bare-metal C exercises for the Microchip PIC16F877A: analog-to-digital conversion, character LCD output and Timer1 delays, with MPLAB X projects and a Proteus simulation.

## Contents

| Path | Behaviour |
|---|---|
| `adc/adc.c` | Reads channel AN0 and shows the value on an LCD |
| `adc/adccc.c` | Toggles LEDs on PORTB using a Timer1 delay |
| `dip-switch/yip.c` | ADC reading shown on an LCD |
| `lcd/lcdb.c` | Toggles LEDs on PORTB using a Timer1 delay |
| `pic-simulation/Code/` | Modular ADC and LCD drivers; shows the AN7 reading as four digits |
| `pic-simulation/Simulation/` | Proteus schematic |

Folder names follow the lab sessions, so they do not always match the code's behaviour; use the table above.

## Toolchain

- MPLAB X IDE with the XC8 compiler
- Proteus 8 for simulation
- 20 MHz crystal (`_XTAL_FREQ` in the simulation project)

Open a folder containing `nbproject/` in MPLAB X, select the source file to build, and load the resulting HEX file into the Proteus schematic or a programmer. Some folders hold two programs with their own `main`, so include only one in the build.
