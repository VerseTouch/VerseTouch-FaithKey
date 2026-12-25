# Bench wiring — nRF52832

This is a development setup, not a released schematic or production pinout. Use the Adafruit Feather nRF52832 with its Arduino bootloader. The Feather does not fit the 6 mm enclosure.

| Feather header | Destination |
|---|---|
| 3V | 3.3 V-compatible display breakout VCC; RTC breakout VCC |
| GND | Common module/switch grounds |
| SCK | LCD SCLK |
| MOSI | LCD SI / DI |
| D10 | LCD SCS / active-high CS |
| SDA | RV-3028 SDA |
| SCL | RV-3028 SCL |
| D5 | VERSE switch to GND |
| D6 | SAVE switch to GND |

Use external 3.3 V I²C pull-ups only if not already provided by the breakout. RTC address is 0x52 (7-bit). No RTC interrupt pin is needed for the current polling implementation. Confirm exact header labels with the [Feather pinout](https://learn.adafruit.com/bluefruit-nrf52-feather-learning-guide/downloads).

Sharp Memory LCD breakout must use the compatible 128×128 monochrome protocol and software VCOM mode. Verify the breakout's supply, logic and EXTMODE wiring before connection; do not wire an unverified bare panel directly. Keep the firmware refresh active while panel power is present, including in later sleep designs. If no tested breakout matches the selected panel, validate an adapter and display driver before integration.

Initial test power: Feather USB port, no LiPo attached. Development board charger may be inappropriate for a 60–100 mAh cell. Do not connect USB 5 V directly to the cell, 3.3 V rail or GPIO. Do not substitute an unprotected pouch. A qualified hardware engineer must select the exact battery, design charge current/thermal sensing and protection, validate USB-C CC/ESD, and release schematic, PCB and enclosure files. RTC backup switching/trickle charging is not configured by the firmware. Use the module supplier's approved configuration; do not enable charging of a non-rechargeable backup cell.

## Final PCB blocks (concept only)

USB-C 5 V → CC sink + ESD → BQ25185 power path → TPS63900 3.3 V → nRF52832 + LCD + RTC; protected 1-cell pouch connects to its qualified charger path. Button GPIO and SWD programming pads require final layout/DFM. Keep tall parts out of the battery bay; keep eyelet loads isolated from the pouch and antenna clearance. See blueprint for stack targets.

## Waterproof design objective

Investigate bonded screen window, continuous perimeter gasket or sealed seam, sealed button membranes and a suitable sealed USB-C solution. The connector, button interfaces, lens, seam and eyelet must be validated in the assembled unit. Do not claim IP67/IP68 or immersion protection until validated. Keep wet equipment disconnected from power; do not charge a wet device. Enclosure sealing must not compress the pouch or compromise battery safety.
