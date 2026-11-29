# Physical Prototype Demonstration

**[▶ Play original demonstration](https://pologram1.github.io/smart-pill-dispenser-esp32-blynk/)**

Watch the original MP4 in the GitHub Pages video player, with playback and fullscreen controls. [Download the video](https://raw.githubusercontent.com/pologram1/smart-pill-dispenser-esp32-blynk/main/demo/Smart_Pill_Dispenser_Prototype_Demonstration.mp4) if preferred.

The original **17-second, 3.6 MB** video shows the assembled ESP32-based dispenser with an illuminated LCD and status indicators.

The screen progresses through `Pastillero / En espera`, `Preparando / Espere...`, and `Listo! retire / Pulse al retirar`, before returning to the standby display.

The recording demonstrates the device's visible local control/status sequence. It does not independently measure the exact number of items released or confirm mobile notification latency. [View the separately documented Blynk notification](../images/blynk_notification.png).

For implementation details, see the [ESP32 firmware](../firmware/Pastillero_Blynk.ino) or [hardware guide](../docs/HARDWARE.md).
