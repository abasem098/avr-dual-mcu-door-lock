# Door Lock System

An embedded C door-lock system built around two ATmega32 microcontrollers. A keypad and LCD handle user interaction while a separate controller manages password verification, motor movement, motion sensing, and the alarm.

**ATmega32 · Embedded C · 16 MHz · Proteus**

## How it works

The HMI collects a four-digit password and exchanges commands and door-state updates with the Control unit over UART at 9600 baud.

| HMI controller | Control controller |
| --- | --- |
| Keypad input and user menu | Password verification |
| Password entry and LCD messages | External EEPROM writes over I²C |
| UART requests and status display | Motor direction, PWM, PIR input, and buzzer |

The application supports password creation and change, a timed opening and closing sequence, a PIR check before closing, and an alarm after repeated incorrect attempts. Password creation runs at startup in the current implementation.

## Hardware

The hardware demonstration used a PDIP microcontroller on a breadboard connected to a TQFP microcontroller on an Eta32mini kit. Both operated at 16 MHz. The Proteus circuit includes a keypad, LCD, PIR sensor, 24C16 EEPROM, buzzer, and L293D motor driver.

## Build and run

Install Python 3 and an AVR toolchain with AVR-GCC, avr-libc, avr-objcopy, and avr-size on PATH. From the repository directory, run

```sh
python build.py
```

Each controller gets an ELF and HEX under its own Debug directory. Import the HMI and Control firmware directories separately as AVR Eclipse projects.

Open [the Proteus circuit](sim/door-lock.pdsprj) in Proteus 8. Set each application ATmega32 to 16 MHz. The Program File paths are relative to the schematic directory.

| Controller | Program File |
| --- | --- |
| HMI | `../firmware/door-lock-hmi/Debug/door-lock-hmi.elf` |
| Control | `../firmware/door-lock-control/Debug/door-lock-control.elf` |

The sensor model also requires `PIRSensorTEP.hex` from its installed Proteus library. Update that component's firmware path if your installation differs.

## Project layout

- `firmware/` contains the application entry points, peripheral drivers, and configuration headers.
- `sim/` contains the Proteus project.

## Testing status

The project was demonstrated in Proteus and on physical hardware during development. A fresh functional run of the packaged binaries in Proteus and on hardware is pending.

The current firmware builds with AVR-GCC 7.3.0 at 16 MHz. The Debug build emits warnings about delay accuracy and missing function declarations in peripheral modules.

## Acknowledgments

The TWI and EEPROM implementations, shared GPIO interface and types, and keypad interface draw on Mohamed Tarek course material. The Timer driver is credited to Claude.
