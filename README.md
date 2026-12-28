# Dual-MCU door lock

Two ATmega32s share the door state over UART. The HMI takes four keypad digits and displays status. Control compares the digits in RAM, writes enrollment data to a 24C16 EEPROM over TWI, drives the DC motor using PWM, reads a PIR sensor, and controls the buzzer.

## Build and run

From this directory run `python build.py` with Python 3, AVR-GCC, avr-libc, avr-objcopy and avr-size on PATH. Each directory under `firmware/` is also an Eclipse AVR project. Import them separately. The verified command-line build used AVR-GCC 7.3.0, GNU99, -O0 and F_CPU=16000000UL. The Eclipse import/build has not been tested. The Debug configuration preserves the original optimization setting. avr-libc warns about delay accuracy at -O0. The HMI LCD module also warns about an undeclared itoa.

Open `sim/door-lock.pdsprj` in Proteus 8. The HMI and Control Program File properties point to their respective `../firmware/door-lock-*/Debug/door-lock-*.elf` files. Both simulated application MCUs are set to 16 MHz to match the firmware. The PIR model retains its own clock and requires PIRSensorTEP.hex at the model's configured Proteus DATA/LIBRARY path.

## Evidence and demo checks

The original author reports simulation and a physical demonstration using a PDIP MCU on a breadboard connected to a TQFP MCU soldered to an Eta32mini kit. The hardware setup used 16 MHz. The oscillator/fuse settings, MCU-to-role mapping, exact flashed revision and individual outcomes remain unconfirmed. The current build uses a 30% opening duty command.

Both new targets compiled, linked and produced ELF/HEX. Both schematic MCU paths resolved during static checks. Runtime on this packaged circuit and physical testing of these binaries are unverified.

1. Start simulation, enter four digits and check that enrollment is acknowledged. Check the UART line for the configured 9600 baud.
2. Choose + and enter the same digits. Observe opening motor direction and duty, hold PIR active during opening, then clear it and time closing.
3. Enter two incorrect attempts. Measure alarm duration and buzzer deassertion. Repeat the lockout without resetting.
4. Power-cycle with the same EEPROM and record whether enrollment is requested again. The current boot code requests enrollment.

## Credits

The TWI and EEPROM implementations, shared GPIO interface and types, and keypad interface draw on Mohamed Tarek course material. The Timer driver is credited to Claude.

Git ignores generated firmware, build intermediates, and machine-specific Proteus workspace files via the repository gitignore.
