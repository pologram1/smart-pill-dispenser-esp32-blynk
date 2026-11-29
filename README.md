# Smart Pill Dispenser | ESP32 + Blynk IoT

**Microprocessors Final Project — Universidad Ana G. Méndez, Gurabo Campus**  
**Authors:** Miguel A. De Jesus-Rosa and Jordi A. Farre Sabillon  
**Professor:** Daniel Ernesto Mera

## Project overview

This educational prototype is a three-compartment smart pill dispenser. Each compartment is intended to hold a distinct pill type (A, B, or C). Using the **Blynk IoT** mobile dashboard, a user can select the weekday, shift (Morning/Afternoon/Night), exact time, and the number of **requested dispensing cycles (0–3)** from each compartment.

At the scheduled time, an **ESP32-WROOM-DA** commands the selected servomotors in sequence so the released items can reach a shared collection tray. A 16×2 I2C LCD, LEDs, and a buzzer display local status and an event can request a mobile notification when the batch is ready.

**Important:** A commanded servo cycle is not a verified pill count. This prototype is **not a clinical or unsupervised medication administration device**. Use inert test objects for evaluation.

## Main features

- 3 independent containers and servo-controlled gates
- 21 weekly schedule slots: 7 weekdays × 3 shifts
- Per-compartment quantities of 0–3 commanded release cycles
- Blynk dashboard with Save and Repeat controls
- Puerto Rico local time (AST, UTC−4), synchronized using NTP
- Persistent schedules and execution records via ESP32 Preferences
- 16×2 LCD, LEDs, buzzer, and a physical collection confirmation button
- Blynk event code: `recordatorio_pastilla`
- Arduino Uno Tinkercad proof-of-concept and 3D-printed housing model

## Evidence and current status

The project materials show a CAD enclosure, an assembled 3D-printed prototype with an illuminated LCD, a configured Blynk dashboard, and a phone screenshot of a received notification. **Measured dispensing accuracy, obstruction/jam reliability, and power-outage recovery remain unverified.** The Blynk dashboard example and received push notification are separate pieces of evidence, not a documented single end-to-end dispense test.

## Repository structure

```text
firmware/
  Pastillero_Blynk.ino       ESP32 source (credentials replaced with placeholders)
docs/
  IEEE_Report.tex           IEEE/Overleaf report with annexes
  HARDWARE.md               GPIO mapping and hardware notes
  BLYNK_SETUP.md            Mobile dashboard and datastream configuration
  TESTING.md                Evidence and remaining test methodology
images/
  README.md                 Image filenames and upload guidance
.gitignore
README.md
```

## Official final deliverables (November 2026)

The team selected these definitive submission PDFs:

- **IEEE technical report:** `Microprocessor_Final_Proyect-3.pdf` (11 pages, with firmware and flowchart appendices).
- **Presentation:** `Smart Pill Dispenser with Scheduled Reminders Presentation.pdf` (14 slides, including mechanical development, assembly, challenges and conclusions).

The source files have been reviewed. **The PDF binaries have not yet been attached to this repository.** When uploading via GitHub, place both in `docs/` and then replace this note with links. Details are recorded in [Official Deliverables](docs/OFFICIAL_DELIVERABLES.md).

The presentation describes tests with aluminum pill substitutes and reports that adjusted mechanics delivered programmed quantities. No per-trial quantitative measurements are included in these PDFs; engineering validation should continue to distinguish reported demonstrations from measured release reliability.

## Final technical datasheet

- [Read the datasheet on GitHub](docs/TECHNICAL_DATASHEET.md)
- [Final revised datasheet LaTeX source](docs/Smart_Pill_Dispenser_Final_Datasheet_Revised.tex) — **added to GitHub**
- The matching two-page PDF (`docs/Smart_Pill_Dispenser_Final_Datasheet_Revised.pdf`) is prepared for upload, but not yet committed.
- See [image assets](images/README.md) for the seven original screenshots and photographs prepared for upload. GitHub currently contains their inventory, not the image files.

## Running the ESP32 firmware

1. Install Arduino IDE and the ESP32 board package.
2. Install libraries: **Blynk**, **ESP32Servo**, **hd44780** (including I2Cexp).
3. Open `firmware/Pastillero_Blynk.ino`.
4. In your **local copy only**, replace `YOUR_WIFI_SSID`, `YOUR_WIFI_PASSWORD`, and `YOUR_BLYNK_AUTH_TOKEN`. Never commit active credentials.
5. Use the connected Blynk template with ID `TMPL2vssFoUW8`, and configure the required virtual datastreams and notification event.
6. Verify servo power, common ground, I2C logic voltage, and wiring before powering motors. Test initially with no pills.
7. Read `docs/BLYNK_SETUP.md` and `docs/HARDWARE.md` for mappings.

**Firmware compatibility note:** The uploaded sketch uses `ledcAttachChannel(...)`, which is associated with newer ESP32 Arduino core versions; check installed core/library versions if compilation fails.

## Academic documentation

- The complete IEEE source (including the firmware appendix and documented flowchart) is in `docs/IEEE_Report.tex`.
- The report uses image filenames under `images/` or the Overleaf project root; image assets must be added separately.
- The physical version uses **NTP**, not a separate DS3231 RTC.

## Credits

Miguel A. De Jesus-Rosa · Jordi A. Farre Sabillon  
Microprocessors — Prof. Daniel Ernesto Mera, Universidad Ana G. Méndez, Gurabo Campus.
