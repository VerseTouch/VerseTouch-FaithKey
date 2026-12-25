# Verification matrix

| ID | Check | Acceptance / status |
|---|---|---|
| SW-01 | Host date and leap year checks | PASS (run tests/run.sh) |
| SW-02 | Daily date rollover; BCD validation | PASS (host) |
| SW-03 | Button bounce, tap, long hold, millis rollover | PASS (host) |
| SW-04 | Random browse range/no immediate repeat | PASS (host) |
| SW-05 | Favorite byte integrity | PASS (host) |
| SW-06 | Arduino nRF52832 compile | Pending target-toolchain build |
| HW-01 | USB-powered display, full text fits | Pending; verify all 12 entries |
| HW-02 | RTC set/read, leap day and midnight, unplug RTC | Pending; no valid-looking stale clock |
| HW-03 | Both buttons, hold exactly once | Pending; check real switches |
| HW-04 | Favorite survives reset, failed/corrupt write | Pending; verify and handle power loss |
| HW-05 | LCD VCOM interval incl. stalled I²C and flash | Pending; scope; satisfy panel datasheet |
| ME-01 | Stack-up, tolerances, pouch clearance | Pending; never compress cell |
| ME-02 | Keyring load, torsion, drop / enclosure safety | Pending; define test loads with engineer |
| PWR-01 | Battery/charger/rail selection & safe limits | Pending; qualified engineer |
| PWR-02 | Current budget and measured runtime | Pending; 80 mAh × 80% / 168h ≈ 0.38 mA average target |
| ENV-01 | Sealing and ingress protection | Pending; test against chosen IP objective with qualified lab |
| RF-01 | Antenna performance / regulatory review | Pending |
| REL-01 | Final CAD, schematics, layout, DFM and compliance | Pending |

Perform software bench validation on USB first, with no miniature cell. Do not immerse, charge, compress, puncture, or otherwise abuse a battery-powered prototype as a DIY test. Design formal battery and ingress tests with qualified personnel and suitable facilities. Product release requires all applicable mechanical, electrical, safety and compliance gates to be completed.
