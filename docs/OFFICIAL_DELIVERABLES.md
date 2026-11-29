# Official Final Report and Presentation

The team designated the following documents as the official final submissions for the Microprocessors project at Universidad Ana G. Méndez, Gurabo Campus.

| Document | Filename | Pages | Scope |
|---|---|---:|---|
| IEEE technical report | `Pastillero_IEEE_Costos_Debajo_Tabla_III.pdf` | 11 | Four-page IEEE body plus diagrams, technical parameters, and ESP32/Blynk firmware appendix |
| Final datasheet | `Smart_Pill_Dispenser_Final_Datasheet_With_Costs.pdf` | 2 | Technical specifications, GPIO, Blynk, photographs and cost table |\n| Final presentation | `Smart Pill Dispenser with Scheduled Reminders Presentation.pdf` | 14 | Introduction, objectives, components, CAD, preliminary Arduino circuit, physical assembly, challenges, conclusions, future work and references |

**Upload status:** The updated report and datasheet **LaTeX source files are on GitHub**, but the PDF binaries still need uploading to the `docs/` folder. The earlier PDF titled `Microprocessor_Final_Proyect-3.pdf` was superseded by the latest report. The presentation PDF also remains pending.

The presentation explicitly reports that the prototype dispensed programmed quantities with aluminum test pieces after mechanical adjustments, but does not include numerical repeated-trial data. It also presents a future plan for dispensing verification and low-stock detection.

To upload the PDFs from GitHub: open `docs/`, choose **Add file → Upload files**, select the latest report, datasheet and presentation PDFs, and commit to `main`. Do not replace the public source code with PDF-extracted text: `firmware/Pastillero_Blynk.ino` remains the editable implementation.
