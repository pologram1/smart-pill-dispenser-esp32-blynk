# Smart Pill Dispenser | ESP32 + Blynk IoT

**A three-compartment pill dispenser with scheduled release, local alerts, and Blynk mobile control.**

**Microprocessors Final Project** · Universidad Ana G. Méndez, Gurabo Campus  
**Developers:** Miguel A. De Jesus-Rosa and Jordi A. Farre Sabillon  
**Instructor:** Prof. Daniel Ernesto Mera

| Physical ESP32 prototype | Blynk mobile dashboard |
|:---:|:---:|
| ![Assembled 3D-printed pill dispenser, LCD and electronics](images/physical_prototype2.png) | ![Blynk scheduler with weekday, shift, time and compartment quantities](images/blynk_interface.png) |
| 3D-printed enclosure, servo gates, LCD and electronics | Select a schedule and quantity for each compartment |

## Quick links

| Explore | Resource |
|---|---|
| **Physical prototype demo** | [What the 17-second recording shows](demo/README.md) · **MP4 upload still pending** |
| **Tinkercad simulation** | [Open the Arduino Uno circuit](https://www.tinkercad.com/things/8TVlpYnye2H-microprocessor-proyect) |
| **Simulation source** | [Arduino Uno sketch](simulation/Smart_Pill_Dispenser_Tinkercad_UNO.ino) · [wiring and operation](simulation/README.md) |
| **Physical firmware** | [ESP32 + Blynk sketch](firmware/Pastillero_Blynk.ino) |
| **Engineering report** | [IEEE Overleaf source](docs/IEEE_Report.tex) |
| **Technical datasheet** | [Overleaf source](docs/Smart_Pill_Dispenser_Final_Datasheet_Revised.tex) · [readable summary](docs/TECHNICAL_DATASHEET.md) |
| **Circuit connections** | [Hardware and GPIO map](docs/HARDWARE.md) |
| **App setup** | [Blynk virtual pins and notifications](docs/BLYNK_SETUP.md) |
| **Testing scope** | [Evidence and tests still needed](docs/TESTING.md) |

## How it works

Each of the three cylindrical containers holds a separate pill type (A, B, or C). In **Blynk**, the user selects a weekday, a shift (Morning, Afternoon, or Night), an exact time, and a requested quantity for each compartment. The ESP32 checks the saved schedule and sequentially commands the relevant servos to release items into a shared collection tray.

The 16×2 I²C LCD, LEDs, and buzzer communicate the operating state. The physical button acknowledges collection. Once a programmed batch reaches the ready state, the ESP32 can request a **Blynk** mobile notification through the `recordatorio_pastilla` event.

**Important distinction:** The firmware counts commanded servo cycles, not individual pills detected by a sensor. Reliable one-pill-per-cycle delivery has not been quantified in the repository's test data.

### Implemented features

- **3** independently controlled dispensing gates
- **21** weekly routine slots (7 days × 3 shifts)
- **0–3** requested release cycles per compartment and routine
- Wi-Fi/NTP time synchronization for Puerto Rico (UTC−4)
- Persistent schedule and execution data using ESP32 Preferences
- LCD status, red/yellow/green indicator LEDs, buzzer, and physical acknowledgment
- Blynk `Save` and guarded `Repeat` controls; real mobile event notifications

## Physical prototype demonstration

The supplied **17-second recording** shows the assembled device's LCD advancing through:

`En espera` → `Preparando / Espere...` → `Listo! retire / Pulse al retirar` → `En espera`.

[Read demonstration notes](demo/README.md). The original recording was renamed `Smart_Pill_Dispenser_Prototype_Demonstration.mp4`; **the MP4 is not yet committed to this repository**. When uploaded, it should be placed at `demo/Smart_Pill_Dispenser_Prototype_Demonstration.mp4`.

The video shows the physical operating sequence, not a measured dispensing success rate. The notification below was documented separately.

![Blynk push notification received on a phone](images/blynk_notification.png)

## Development stages

1. **Electronics concept:** Arduino Uno Tinkercad simulation with three servos, LCD, LEDs, buzzer, and ACK / TEST / DISPLAY MENU buttons. Simulated events occur at 30, 60, and 90 seconds.
2. **Mechanical design:** Three-reservoir CAD design, followed by a 3D-printed housing and shared collection tray.
3. **Physical controller:** ESP32-WROOM-DA firmware with weekly scheduling, nonvolatile memory, servo control, local alarms, and Blynk connectivity.
4. **Demonstration:** Assembled LCD-equipped device and an observed Blynk phone notification, with separate photo and video evidence.

| CAD front view | CAD top view |
|:---:|:---:|
| ![Front CAD of pill dispenser with tray](images/cad_front.png) | ![CAD top view of three reservoirs](images/cad_top.png) |

## Repository structure

```text
smart-pill-dispenser-esp32-blynk/
├── README.md
├── firmware/
│   └── Pastillero_Blynk.ino
├── simulation/
│   ├── Smart_Pill_Dispenser_Tinkercad_UNO.ino
│   └── README.md
├── demo/
│   └── README.md                   # MP4 upload pending
├── docs/
│   ├── IEEE_Report.tex
│   ├── Smart_Pill_Dispenser_Final_Datasheet_Revised.tex
│   ├── TECHNICAL_DATASHEET.md
│   ├── HARDWARE.md
│   ├── BLYNK_SETUP.md
│   ├── TESTING.md
│   └── OFFICIAL_DELIVERABLES.md
└── images/
    └── 9 project photographs and screenshots
```

## Getting started with the ESP32

1. Install the Arduino IDE and ESP32 board platform.
2. Install the **Blynk**, **ESP32Servo**, and **hd44780** libraries.
3. Open [`firmware/Pastillero_Blynk.ino`](firmware/Pastillero_Blynk.ino).
4. Insert your **own** Wi-Fi credentials and Blynk authentication token into a private local copy. Never commit actual credentials.
5. Configure the Blynk datastreams and `recordatorio_pastilla` event following [the setup guide](docs/BLYNK_SETUP.md).
6. Check pin assignments, servo supply capacity and common ground using the [hardware guide](docs/HARDWARE.md). Start with empty gates, then inert test objects.

The Arduino simulation is a separate proof of concept: it does not send a real phone notification or implement the ESP32's Blynk scheduling. The physical firmware uses **NTP**, not a DS3231 module. Compatibility with an installed ESP32 board-core version should be confirmed when compiling.

## Documentation and limitations

- **IEEE report:** Four-page technical body followed by diagrams, hardware parameters, and firmware appendices.
- **Datasheet:** ESP32 pinout, Blynk configuration, operational states and a **$54.14 reference subtotal** for listed electronic components (not an actual purchase total).
- **Evidence:** Nine project images are already stored in [`images/`](images/). The compiled PDF deliverables and demo MP4 are pending upload.
- **Validation:** The presentation reports release of aluminum test pieces after mechanical adjustments. The repository does not provide repeated-trial accuracy rates, jam statistics, or measured notification latency.

**This is an engineering prototype, not a certified medical device. It is not suitable for unsupervised medication administration.**

---

**Project authors:** Miguel A. De Jesus-Rosa · Jordi A. Farre Sabillon  
**Course:** Microprocessors · **Professor:** Daniel Ernesto Mera  
**Institution:** Universidad Ana G. Méndez, Gurabo Campus
