# Blynk IoT setup

## Template

- Template name: `Pastillero`
- Template ID: `TMPL2vssFoUW8`
- Hardware: ESP32
- Network: Wi-Fi

## Virtual datastreams (as used in the submitted firmware)

| Virtual pin | Purpose |
|---|---|
| V0 | Buzzer test (while waiting) |
| V1 | Device status text |
| V3 | Schedule editor messages |
| V5 | Day selection |
| V6 | Shift: Morning / Afternoon / Night |
| V7 | Time in seconds since midnight |
| V8 | Compartment 1 requested cycles (0–3) |
| V9 | Compartment 2 requested cycles (0–3) |
| V10 | Compartment 3 requested cycles (0–3) |
| V11 | Save routine |
| V12 | Repeat an interrupted routine after physical confirmation |

The current firmware **does not use V2 or V4**, which appeared in an older version.

## Example

Select Thursday → Afternoon → 21:39 → compartment quantities `3,3,3` → **Guardar**. This is the example visible in the dashboard screenshot, not a measured physical drop count. Different routines can request different amounts from each compartment.

## Push notification

Configure the Blynk Event with code `recordatorio_pastilla` and enable the relevant mobile notifications. When a batch reaches the ready state and the device is connected, the sketch invokes `Blynk.logEvent(...)`.

A phone screenshot demonstrates receipt of a Friday Afternoon ready notification. Its latency and link to a measured release event have not been quantified.

## Security

Replace the placeholder authentication token only in a private local sketch or a secure environment. Do not put the active Blynk token or Wi-Fi password in GitHub.
