# Hardware and connections

## Physical ESP32 pinout (from the supplied firmware)

| Component | ESP32 GPIO |
|---|---|
| Servo 1 / Servo 2 / Servo 3 | 25 / 26 / 27 |
| Red / Yellow / Green LED | 16 / 17 / 18 |
| PWM buzzer | 13 |
| Physical collection ACK button | 32 (INPUT_PULLUP) |
| LCD 16×2 I2C SDA / SCL | 21 / 22 |

The physical firmware exposes only **one** local acknowledgement button. The separate **ACK, TEST, DISPLAY MENU** controls belonged to the earlier Arduino Uno Tinkercad simulation.

## Gate motion (software parameters)

- Closed: 0°
- Open: 90°
- Open interval: 1500 ms
- Pause after closing: 700 ms
- Scheduling check interval: 500 ms

These are commands, not verified gate geometry or physical dispensing performance.

## Electrical considerations

- Use a regulated servo power supply sized for motor current, and **share ground** with the ESP32.
- Do not power servo motors directly from ESP32 GPIO pins.
- Verify the LCD I2C backpack pull-ups do not expose 3.3 V ESP32 input pins to 5 V.
- Use current-limiting resistors with LEDs and a suitable buzzer driver if required by the specific device.
- Review wiring and safe handling before energizing the prototype.

The CAD model depicts three cylindrical reservoirs and a common collection tray. The report contains related figures and photographs.
