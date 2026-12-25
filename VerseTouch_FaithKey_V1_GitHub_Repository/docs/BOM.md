# Bill of materials — candidate / unpriced

## Bench proof of concept (not enclosure parts)

| Qty | Part | Purpose |
|---:|---|---|
| 1 | Adafruit Feather nRF52832 | Arduino development |
| 1 | Compatible 128×128 Sharp Memory LCD breakout | Reflective display; software VCOM |
| 1 | RV-3028-C7 RTC breakout | Date/time |
| 2 | Normally open tactile switches | Active-low inputs |
| 1 set | Jumper wires, breadboard, USB data cable | USB-powered bench |
| as needed | 3.3 V I²C pull-ups | Only if absent from modules |

## Production candidates (not approved AVL)

| Qty | Reference | Sourcing / validation |
|---:|---|---|
| 1 | nRF52832 radio module | Exact module/antenna clearance, certifications |
| 1 | Sharp LS013B7DH03 class reflective panel | Exact availability, voltage, FPC, VCOM, readability |
| 1 | RV-3028-C7 RTC | Backup and interrupt topology |
| 1 | BQ25185 | Charger/power path; current, thermistor, termination approval |
| 1 | TPS63900 | Regulator; verify rail and current |
| 1 | 3.7 V nominal protected LiPo, target 60–100 mAh | 28×23×2.3 mm target; cell supplier safety/clearance specs |
| 1 | Low-profile USB-C receptacle | CC sink, ESD, port seal, mechanical fit |
| 2 | Low-profile tactile actuators | Sealed membrane and tolerance |
| 1 | Custom PCB, target 0.65 mm | Stack-up and layout review |
| 1 set | Passives, connector/FPC, SWD pads | Exact values follow schematic |
| 1 set | Enclosure, optical window, insulation, gasket, reinforced ring | Mechanical and ingress testing |

The 6 mm total section budget assumes 0.55 mm window, 0.85 mm panel+flex, 0.15 mm spacer, 0.65 mm PCB, 0.15 mm insulation, 2.30 mm protected cell, 0.60 mm free-space target, 0.65 mm cover, 0.10 mm residual tolerance. Confirm every layer and supplier-required expansion clearance; revise thickness if needed. Pricing and lead times are TBD.
