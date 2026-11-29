# Smart Pill Dispenser — Physical Prototype Demonstration

**Video filename:** `Smart_Pill_Dispenser_Prototype_Demonstration.mp4`

## Demonstration

This approximately 17-second recording shows the assembled ESP32-based pill dispenser operating. The 3D-printed three-compartment enclosure, mounted 16×2 I²C LCD, status LEDs, servo assembly and adjacent breadboard are visible.

The display visibly progresses through these states:

1. **Standby** — `Pastillero / En espera`
2. **Preparation** — `Preparando / Espere...`
3. **Ready for collection** — `Listo! retire / Pulse al retirar`
4. **Return to standby** — `Pastillero / En espera`

The recording supports the operation of the physical control/display sequence. A video alone does not establish exact pills released, success percentages or app notification delivery.

## Video file

The original user-supplied recording has been renamed to `Smart_Pill_Dispenser_Prototype_Demonstration.mp4`. **The binary MP4 is not yet committed to GitHub.** To add it, open the `demo/` folder in the GitHub repository and select **Add file → Upload files**, then upload the renamed MP4 and commit the change.

For circuit simulation, see [Tinkercad simulation](../simulation/README.md). For the physical ESP32/Blynk implementation, see [ESP32 firmware](../firmware/Pastillero_Blynk.ino).
