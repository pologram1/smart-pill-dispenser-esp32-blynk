# Smart Pill Dispenser — ESP32 + Blynk IoT

**Three-compartment automatic pill dispenser with scheduled release and mobile reminders.**

Microprocessors Final Project · Universidad Ana G. Méndez, Gurabo Campus  
**Developers:** Miguel A. De Jesus-Rosa and Jordi A. Farre Sabillon  
**Professor:** Daniel Ernesto Mera

| Physical prototype | Blynk scheduling interface |
|:---:|:---:|
| ![Assembled smart pill dispenser with LCD](images/physical_prototype2.png) | ![Blynk mobile dashboard](images/blynk_interface.png) |

## Watch the prototype in operation

**[▶ Play original demonstration](https://pologram1.github.io/smart-pill-dispenser-esp32-blynk/)**

[![Play original demonstration](images/physical_prototype2.png)](https://pologram1.github.io/smart-pill-dispenser-esp32-blynk/)

The video opens in a player hosted with **GitHub Pages**, so visitors can play and pause the original MP4 without downloading it. [Download the original video](https://raw.githubusercontent.com/pologram1/smart-pill-dispenser-esp32-blynk/main/demo/Smart_Pill_Dispenser_Prototype_Demonstration.mp4) if needed.

The recording shows the assembled dispenser moving from standby to preparation, showing the ready-for-collection message, and returning to standby. It does not establish a measured number of pills released.

[Video details](demo/README.md) · [View received Blynk notification](images/blynk_notification.png)

## Final documents

The current final report is available as a directly linked PDF. The technical datasheet remains in `docs/`:

- **[📄 View / Download Current Final IEEE Report (PDF — Version 7)](https://drive.google.com/file/d/1gbIqBHiTNGffaIbop0Mm-R8-ndDekwGk/view?usp=drivesdk)** — 11 pages, technical report with annexes and complete ESP32/Blynk firmware listing. Hosted on Google Drive; link access may require the owner's sharing permission.
- [Previous report stored in GitHub](docs/PastilleroReport.pdf) — superseded; **not the current report**.
- **[Final Technical Datasheet (PDF)](docs/Smart_Pill_Dispenser_Final_Datasheet_With_Costs.pdf)** — 2 pages, including the component-cost table.

Additional engineering information: [ESP32 wiring](docs/HARDWARE.md) · [Blynk setup](docs/BLYNK_SETUP.md) · [Testing and validation](docs/TESTING.md).

## How the system works

The three separate reservoirs are intended for different pill types (A, B and C). The user configures a weekday, morning/afternoon/night shift, precise time and requested number of releases from each compartment through **Blynk IoT**. When the schedule is due, the ESP32 actuates the appropriate servo gates in sequence to release test objects toward a common tray.

The system uses a 16×2 I²C LCD, red/yellow/green LEDs, a buzzer, and a physical acknowledgement button. Blynk can send a ready-for-collection mobile notification.

The current firmware supports **21 weekly routine slots**, **0–3 requested servo cycles per compartment**, NTP synchronization (Puerto Rico UTC−4), and persistent schedule storage.

A commanded gate cycle is not the same as a verified individual pill count; numerical release accuracy has not been established.

## Software and simulation

| Project component | Source |
|---|---|
| ESP32 + Blynk firmware | [`firmware/Pastillero_Blynk.ino`](firmware/Pastillero_Blynk.ino) |
| Arduino Uno simulation code | [`simulation/Smart_Pill_Dispenser_Tinkercad_UNO.ino`](simulation/Smart_Pill_Dispenser_Tinkercad_UNO.ino) |
| Preliminary Tinkercad simulation | [Open original Tinkercad circuit](https://www.tinkercad.com/things/8TVlpYnye2H-microprocessor-proyect) |
| Simulation wiring and controls | [`simulation/README.md`](simulation/README.md) |

The Arduino Uno simulation uses 30-, 60-, and 90-second test events and prints a **simulated** phone notification to the Serial Monitor. The physical ESP32 system instead uses Blynk for remote scheduling and notifications.

## Design and project evidence

| CAD front view | CAD top view |
|:---:|:---:|
| ![Front view of CAD model and tray](images/cad_front.png) | ![Top view of CAD model and three reservoirs](images/cad_top.png) |

The `images/` folder also contains the three Tinkercad circuit/display screenshots, the 3D-printed enclosure before assembly, the powered physical prototype, and the Blynk application/notification screenshots.

## Running the ESP32 firmware

1. Install Arduino IDE with the ESP32 board platform.
2. Install **Blynk**, **ESP32Servo**, and **hd44780** libraries.
3. Open [the firmware](firmware/Pastillero_Blynk.ino) and configure your own Wi-Fi and Blynk credentials **locally**. Never commit actual authentication tokens or passwords.
4. Follow the [Blynk dashboard setup](docs/BLYNK_SETUP.md) and [GPIO wiring guide](docs/HARDWARE.md).
5. Test initially with empty compartments, then inert test objects. Verify external servo power, common ground, LCD logic voltage and gate movement before use.

**Prototype limitation:** This is not a certified medical device and should not be used for unsupervised medication administration. Repeatable release accuracy, jam behavior, and outage recovery still require documented physical testing.

---

**Miguel A. De Jesus-Rosa** · **Jordi A. Farre Sabillon**  
Universidad Ana G. Méndez, Gurabo Campus · Microprocessors
