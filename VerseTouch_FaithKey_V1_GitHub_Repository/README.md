# VerseTouch FaithKey V1 — Ultra Slim

**Engineering Tomorrow.** | Concept / firmware alpha | Rev B · 24 December 2026

![FaithKey V1 concept render](media/FaithKey_V1_Concept.png)

FaithKey is an offline digital scripture key holder designed to carry a daily reminder of faith in a compact, keyring-friendly device. This repository contains the existing mechanical blueprint and the first Arduino firmware for bench development.

> **Development status:** Concept engineering + prototype source. Not a released, fabricated, waterproof-certified or battery-tested product. Do not send the conceptual drawing as production-ready CAD or Gerber files.

## Hardware targets

| Item | Rev B target |
|---|---|
| Housing | 62 × 36 × 6 mm (keyring excluded; 62 mm ≈ 2.44 in) |
| Controller | Nordic nRF52832 module, BLE-capable |
| Display | 1.28-inch 128 × 128 reflective monochrome LCD, Sharp LS013B7DH03 class |
| Real-time clock | Micro Crystal RV-3028-C7, I²C |
| Power | Protected single-cell Li-polymer, 3.7 V nominal, 60–100 mAh sourcing target |
| Battery envelope | 28 × 23 × 2.3 mm provisional, including protection |
| Charging / rail | USB-C 5 V input, BQ25185 and TPS63900 proposed |
| Controls | Two tactile buttons, keyring eyelet |
| Enclosure | Water-resistant / waterproof design objective; no verified IP rating |
| Runtime | 7-day goal, not measured |

## Firmware features

- Offline KJV scripture library (12 entries), selectable without internet.
- Stable verse of the day based on the date; next button browses without immediate repeats.
- Clock and date, with USB serial time setup and explicit invalid-RTC indication.
- Store one favorite in LittleFS flash and recall it after restart.
- Debounced short and long press input; periodic LCD refresh to maintain VCOM.
- Battery field is deliberately unimplemented/unavailable in the bench build.

| Button | Tap | Hold ~0.8 s |
|---|---|---|
| > VERSE | Browse verse | Toggle clock / verse page |
| + SAVE | Recall saved verse | Save current verse |

Planned: calibrated battery gauge and warning, BLE time sync and verse updates, silent reminders, RTC-driven sleep, production pin mapping and power optimization. BLE is not enabled in this firmware. Display needs ambient light.

## Repository contents

- [Blueprint PDF](docs/blueprint/VerseTouch_FaithKey_V1_Ultra_Slim_Blueprint.pdf) — 3 pages of original Rev B concept documentation.
- [Blueprint PNG](docs/blueprint/VerseTouch_FaithKey_V1_Ultra_Slim_Blueprint.png).
- [Arduino sketch](firmware/FaithKeyV1/FaithKeyV1.ino) and supporting headers.
- [Bill of materials](docs/BOM.md) — separate prototype and production candidate parts.
- [Bench wiring](docs/WIRING.md).
- [Firmware setup and commands](docs/FIRMWARE.md).
- [Validation checklist](docs/TEST_PLAN.md).
- [Engineering references](docs/REFERENCES.md).
- [Host tests](tests/) and [GitHub Actions workflow](.github/workflows/ci.yml).

## Quick start (Arduino IDE)

1. Install Arduino IDE 2 and add this Additional Boards Manager URL:
   `https://adafruit.github.io/arduino-board-index/package_adafruit_index.json`.
2. Install **Adafruit nRF52 by Adafruit**, and select **Adafruit Feather nRF52832**.
3. Install **Adafruit SHARP Memory Display**, **Adafruit GFX Library** and **Adafruit BusIO** from Library Manager. LittleFS is bundled with the board core.
4. Wire the compatible LCD breakout, RV-3028 breakout and two switches according to [WIRING](docs/WIRING.md). Use USB power only for initial testing; do not attach the proposed miniature battery to the development board.
5. Open `firmware/FaithKeyV1/FaithKeyV1.ino`, select the serial port and verify/upload after reviewing wiring.
6. In Serial Monitor at 115200 baud, send your local date/time using the format `TIME YYYY-MM-DD HH:MM:SS`. Example: `TIME 2026-12-24 18:45:00`. Send `GET` for a readout. Set local time manually; no timezone/DST conversion yet.

### Test without a physical board

From the repository root on macOS (with Xcode command line tools installed) or Linux:
```bash
bash tests/run.sh
```
Host tests validate the pure C++ logic only. The workflow attempts Arduino-target compilation on push/PR. No Arduino target compile or live hardware test was performed for this package; verify before using it on hardware.

## Upload to GitHub

Suggested repository name: **VerseTouch-FaithKey** under the VerseTouch account. Create an empty repository, extract this ZIP and upload its contents including the hidden `.github` directory and `.gitignore`. GitHub Desktop or Git CLI will include dotfiles automatically. Choose visibility deliberately; blueprints reveal product design details. No open-source license has been selected; decide separately whether to license hardware, firmware and branding before accepting third-party contributions.

© 2026 VerseTouch.
