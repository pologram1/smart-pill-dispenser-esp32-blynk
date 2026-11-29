# Smart Pill Dispenser | ESP32 + Blynk IoT

**Microprocessors Final Project — Universidad Ana G. Méndez, Gurabo Campus**  
**Authors:** Miguel A. De Jesus-Rosa and Jordi A. Farre Sabillon  
**Professor:** Daniel Ernesto Mera

## Project overview

This prototype is a three-compartment smart pill dispenser. Each compartment is intended to hold a distinct pill type (A, B, or C). Using the **Blynk IoT** mobile dashboard, a user can select the weekday, shift (Morning/Afternoon/Night), exact time, and the number of **requested dispensing cycles (0–3)** from each compartment.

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

## Latest IEEE report and technical datasheet (November 2026)

The most recent **editable Overleaf sources** are now in the repository:

- [Latest IEEE report — LaTeX](docs/IEEE_Report.tex): 11-page report with four-page main body, grouped evidence figures, flowchart, full firmware appendix, and a $54.14 component-cost table immediately below the hardware-parameter table.
- [Latest Smart Pill Dispenser Datasheet — LaTeX](docs/Smart_Pill_Dispenser_Final_Datasheet_Revised.tex): revised two-page datasheet including the same estimated component-cost subtotal.
- [Readable datasheet summary](docs/TECHNICAL_DATASHEET.md) and [official deliverables information](docs/OFFICIAL_DELIVERABLES.md).
- [Final presentation documentation](docs/OFFICIAL_DELIVERABLES.md): the slides remain unchanged.

**PDF upload status:** The exact PDFs matching these revisions have not yet been committed to GitHub. Use the GitHub file-upload interface to add `docs/Pastillero_IEEE_Costos_Debajo_Tabla_III.pdf` and `docs/Smart_Pill_Dispenser_Final_Datasheet_With_Costs.pdf`. The previous report PDF `Microprocessor_Final_Proyect-3.pdf` is an earlier version.

The seven original photographs/screenshots are inventoried in [images/README.md](images/README.md); binary image uploads are also pending.

## Tinkercad preliminary simulation

- [Open the original Arduino Uno simulation in Tinkercad](https://www.tinkercad.com/things/8TVlpYnye2H-microprocessor-proyect)
- [View the complete Arduino Uno source](simulation/Smart_Pill_Dispenser_Tinkercad_UNO.ino)
- [Simulation instructions and wiring](simulation/README.md)

This preliminary circuit uses an Arduino Uno, an I²C LCD, three servos, LEDs, a buzzer, and **ACK / TEST / DISPLAY MENU** controls. The 30-, 60-, and 90-second events are for simulation. Its Serial Monitor "phone notification" is **simulated only**; the final ESP32 firmware implements Blynk IoT notifications.

## Physical prototype demonstration

- [Demonstration details](demo/README.md) — 17-second recording of the real ESP32 prototype changing from standby to preparation, ready for collection, and back to standby.
- Suggested video filename: `demo/Smart_Pill_Dispenser_Prototype_Demonstration.mp4`.
- **Video upload pending:** The renamed MP4 is prepared separately and must still be uploaded to the GitHub `demo/` folder.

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
