# Smart Pill Dispenser — Technical Datasheet

**ESP32-WROOM-DA + Blynk IoT | Three-compartment scheduled dispenser**  
**Authors:** Miguel A. De Jesus-Rosa and Jordi A. Farre Sabillon — Universidad Ana G. Méndez, Gurabo Campus  
**Date:** November 2026

## Project status

The ESP32-controlled, 3D-printed prototype has been assembled. Project evidence shows a powered LCD and indicator, a Blynk mobile configuration dashboard, and a Blynk push notification received on a phone. The presentation reports demonstrations with aluminum pill substitutes after mechanical adjustments. Quantitative repeatability, obstruction rates and outage recovery remain unverified.

## Device overview

This system has three separate reservoirs, intended for distinct pill types A, B and C. In Blynk, the user selects a weekday, morning/afternoon/night shift, exact time and 0–3 requested servo cycles per compartment. The ESP32 commands each selected gate in sequence. A common tray receives the dispensed objects, while the LCD, LEDs, buzzer and Blynk Event provide status.

**A servo cycle is not verified to release exactly one pill.**

## Technical characteristics

| Parameter | Implemented configuration |
|---|---|
| Controller | ESP32-WROOM-DA, Wi-Fi, 3.3-V GPIO |
| Reservoirs | 3 separate compartments, shared collection tray |
| Scheduling | 21 weekly routines (7 weekdays × 3 shifts) |
| Quantity | 0–3 requested cycles for each compartment |
| Clock | NTP, Puerto Rico AST (UTC−4) |
| Servo parameters | 0° closed, 90° open; 1500 ms open, 700 ms pause after closing |
| Local user interface | 16×2 I²C LCD, status LEDs, buzzer, physical ACK button |
| Data storage | ESP32 Preferences nonvolatile memory |
| Blynk | Scheduling, status, Save, guarded Repeat, event notification |
| Power | Regulated servo supply of suitable rating; common ground |

**Sequence:** Configure weekday and shift → select time and quantities → save → wait for NTP time match → run selected servo cycles → signal that tray is ready → physical acknowledgement.

**Example only:** Thursday Afternoon at 21:39 with A = 2, B = 1 and C = 3 requested cycles. This example is not a measured drop-count test.

## Estimated component costs

| Component | Estimated price |
|---|---:|
| ESP32 board (1) | $15.00 |
| Servo motors (3-pack) | $10.99 |
| I²C LCD 16×2 (1) | $8.50 |
| Breadboard and jumper wires (set) | $9.95 |
| Piezo buzzer (1) | $1.50 |
| LEDs (25-pack) | $4.95 |
| 220 Ω resistors (25-pack) | $0.75 |
| Pushbuttons (10-pack) | $2.50 |
| **Total for listed parts** | **$54.14** |

*Reference estimate only, excluding enclosure printing, power supply, shipping and taxes.*

## ESP32 wiring

| Component | GPIO |
|---|---|
| Servo 1 / 2 / 3 | 25 / 26 / 27 |
| Red / yellow / green LEDs | 16 / 17 / 18 |
| PWM buzzer | 13 (LEDC channel 15) |
| Physical ACK switch | 32 (active-low INPUT_PULLUP) |
| LCD SDA / SCL | 21 / 22 |

## Blynk datastream register

| Pin | Purpose |
|---|---|
| V0 | Buzzer test |
| V1 | Device-state text |
| V3 | Editor and save feedback |
| V5 / V6 | Weekday / shift |
| V7 | Time (seconds since midnight) |
| V8 / V9 / V10 | Three independent quantities |
| V11 | Save programmed routine |
| V12 | Guarded repeat after physical tray-clearance confirmation |

**Blynk event:** `recordatorio_pastilla`. The firmware calls `Blynk.logEvent()` when the batch is ready and the device is connected. A phone screenshot demonstrates receipt of a notification, but not reliability or delivery latency.

## Controller states and recovery

- **ESPERA:** Waiting for next scheduled routine.
- **SIRVIENDO:** Executing servo cycles in sequence.
- **LISTO:** Collection ready; activate reminder.
- **INTERRUMPIDO / PUEDE_REPETIR:** After interrupted dispensing, tray clearance and physical confirmation are required for guarded repeat.
- **ERROR_MEMORIA:** Block dispensing when execution records are invalid.

## Mechanical design and verification

The CAD model contains three separate reservoirs, servo-controlled outlets and a common collection tray. The final presentation reports demonstrations using aluminum substitutes after mechanical adjustments, but there are no repeated-trial statistics in the submitted technical report. Test item-count accuracy, jams, electrical safety, power/network outage recovery and notification delivery before broader use. This is not a certified medical device.

**Files:** [Revised Overleaf source](Smart_Pill_Dispenser_Final_Datasheet_Revised.tex), [full IEEE report source](IEEE_Report.tex), [image inventory](../images/README.md).  
**Documentation:** [Blynk](https://docs.blynk.io/), [Espressif Arduino-ESP32](https://docs.espressif.com/projects/arduino-esp32/en/latest/), [Tinkercad](https://www.tinkercad.com/circuits).
