# Build timeline · الخط الزمني

Every milestone of the RF 315MHz remote, newest first.

## 2026-12-09 — Final build and demo ✅
- Modules mounted on 3D-printed plates: **SEND** (Uno, button, FS1000A) and **RX** (XY-MK-5V, blue LED), with antennas on both.
- Demo video: every press toggles the LED, and the Serial Monitor logs each `PRESS` with its transitions and % HIGH. Media: [`docs/media/`](docs/media/)

## 2026-12-09 — Project published
- Repository opened as a public portfolio of the build (all rights reserved).

## 2026-12-08 — Final wiring working ✅
- All parts on the Uno's shared 5V/GND; LED moved to a sinking connection on D8 (`LOW` = on).
- Found the button wired to GND instead of 5V, so the transmitter never sent. Fixed.
- Press signal measured at 5–10 transitions per 20 ms: threshold lowered to 4, antennas soldered.
- Every press toggles the LED.

## 2026-12-06 — Toggle firmware
- Serial logs showed the receiver is quiet at idle and gives only a short burst at each press, then fades even while the button is held.
- Firmware rewritten: detect the burst, toggle the LED, 400 ms lockout.

## 2026-12-06 — First build
- FS1000A transmitter with no MCU (button + battery), XY-MK-5V receiver on Arduino Uno.
- Fixed DATA wired to D0/D1 (USB serial) → moved to D2.
