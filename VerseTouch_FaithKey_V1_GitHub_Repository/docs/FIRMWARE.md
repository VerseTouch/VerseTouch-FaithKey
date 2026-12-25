# Firmware notes

Target: Arduino Adafruit Feather nRF52832 (FQBN `adafruit:nrf52:feather52832`). The PCB adaptation needs its own pin map and bootloader/SWD configuration. See README for IDE setup.

- `Core.h`: native-testable date/calendar, BCD, button debounce, daily selection, pseudo-random browsing and favorite integrity.
- `Rtc.h`: RV-3028 I²C calendar read/write, status PORF check and 24-hour mode, rollover retry. Rejects invalid date/time. Does not touch battery-backup or trickle-charge configuration.
- `Verses.h`: short KJV verse corpus, stable ordering. Favorites currently stored by array index; do not reorder entries without migration.
- `Config.h`: development pins and scheduler.
- `FaithKeyV1.ino`: UI, Serial, persistent single favorite, display/polling loop.

## Serial commands

At 115200 baud, use a line ending (NL or CR+NL).

| Command | Meaning |
|---|---|
| TIME YYYY-MM-DD HH:MM:SS | Set local date/time (2000–2099), no timezone conversion |
| GET | Print last valid sampled clock, or error |

RTC must be attached and initialized. On lost power, invalid or missing RTC, the display requests setup. No automatic compile-date reset. Daily selection is calendar deterministic, changing at local midnight; browsing is pseudorandom and avoids immediate repeats. Long SAVE writes a favorite, tap SAVE recalls it. Readback checks two bytes (index and complement). The bench storage replaces the old file; interruption during write may lose the old favorite. Production should use transactional replacement and versioned verse IDs.

Memory LCD must receive periodic VCOM inversion: refresh is scheduled at least every 500 ms under normal loop operation. Check timing under bus faults, flash writes, startup and sleep on the actual display. No deep sleep, battery percentage, BLE, silent reminder or charge control implemented. Battery field on clock page reads unavailable. Production battery monitoring requires a qualified/calibrated sensing path and cell-specific discharge characterization; the firmware is not battery protection.

The host tests do not test the I²C/SPI/flash libraries or electrical hardware. GitHub Actions runs host logic and attempts a core/library compile; first successful compile and on-target testing remain release gates. Record exact versions after a passing build.
