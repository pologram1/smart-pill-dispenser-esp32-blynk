# Arduino Uno — Tinkercad Preliminary Simulation

**Tinkercad project:** https://www.tinkercad.com/things/8TVlpYnye2H-microprocessor-proyect

**Sketch:** [Smart_Pill_Dispenser_Tinkercad_UNO.ino](Smart_Pill_Dispenser_Tinkercad_UNO.ino)

## Purpose

This is the preliminary **Arduino Uno** circuit simulation developed before the physical ESP32 + Blynk dispenser. It demonstrates three servo-controlled gates, an I²C 16×2 LCD, LED indicators, a buzzer, and three local buttons. The short programmed delays simulate dose reminders so the circuit can be tested without waiting for real medication schedules.

This simulation is **separate from** the physical [ESP32 + Blynk firmware](../firmware/Pastillero_Blynk.ino). It uses simulated elapsed-time events, not Wi-Fi, NTP, persistent weekly scheduling or actual smartphone push notifications.

## Simulated schedule

| Compartment | Time after startup | Servo |
|---|---:|---|
| 1 | 30 seconds | D9 |
| 2 | 60 seconds | D10 |
| 3 | 90 seconds | D11 |

These are **simulated seconds**, not clock-time medication settings. After a gate opens, it closes automatically after 2 seconds and the user can acknowledge the reminder with **ACK**.

## Arduino Uno wiring (as defined in the supplied sketch)

| Component | Pin |
|---|---|
| Servo 1 / 2 / 3 | D9 / D10 / D11 |
| Piezo buzzer | D8 |
| Red / green / yellow LEDs | D2 / D3 / D4 |
| ACK / TEST / DISPLAY MENU buttons | A0 / A1 / A2 |
| I²C LCD SDA / SCL | A4 / A5 |

Buttons are declared `INPUT_PULLUP` and are active LOW. The LCD sketch uses address `0x27`; verify it matches the simulated module. LED circuits require current-limiting resistors. Do not draw servo motor power directly from a microcontroller I/O pin.

## Buttons

- **ACK**: Acknowledge the current reminder after the gate has closed.
- **TEST**: Cycle manually through the three gates.
- **DISPLAY MENU**: Switch between elapsed time and dose status on the LCD.

## Phone notification clarification

The sketch prints `[PHONE NOTIFICATION SIMULATED]` to the **Serial Monitor only**. It does not connect to the internet or send a real mobile notification. Actual Blynk notifications belong to the ESP32 implementation.

The source file was committed as supplied; this repository update does not claim a new build or simulator validation.
