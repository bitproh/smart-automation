# smart-automation

## Bluetooth & Manual Home Automation (LPC21xx)

Embedded C program for Keil µVision4 (`bleautomation.c`) that controls two outputs (Bulb via `P0.17` / `led1` and Fan via `P0.18` / `led2`) with a mode indicator (`P0.19` / `led3`) over GPIO and UART0 (9600 baud).

### Modes & Controls
* **Mode toggle (`sw3` / `P0.16`):** Switches between Manual mode (`mode == 1`, `led3` cleared) and Bluetooth/UART mode (`IOSET0 = led3`).
* **Manual mode:** `sw1` (`P0.14`) toggles the Bulb state and logs `BULB ON` / `BULB OFF`; `sw2` (`P0.15`) toggles the Fan state and logs `FAN ON` / `FAN OFF`.
* **Bluetooth mode:** Reads characters from UART0 (`U0LSR` / `U0RBR`) and echoes input:
  * `a` / `b`: Bulb ON / OFF
  * `c` / `d`: Fan ON / OFF
  * Other characters: Sends `Invalid option`
```[cite: 1, 2, 3, 4]
