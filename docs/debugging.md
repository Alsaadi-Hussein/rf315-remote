# Debugging log · سجل التصحيح

What went wrong during the build, how each problem was found, and the fix.

## 1. RX LED stuck on, garbage in Serial, reading always 0
- **Seen:** the Uno's RX LED stayed lit, the Serial Monitor printed `�A��`, and the code read 0 on D2.
- **Cause:** the receiver's DATA wire was on D0/D1 (the USB serial pins), not D2.
- **Fix:** moved DATA to D2. Rule kept since: nothing on D0/D1.

## 2. The receiver behaved the opposite of what was expected
- **Assumption:** the receiver outputs noise with no transmission and goes quiet on a carrier, so the first firmware counted transitions and lit the LED when they dropped.
- **Measured (serial logs, 2026-12-06):**
  - idle: 0–3 transitions per 50 ms window
  - each press: one burst, 63–88 transitions in a 50 ms window
  - button held: back to quiet after about 40–50 ms
- **Why:** the receiver's data slicer compares the demodulated signal with its own average, so a long steady carrier fades out. Real ASK links send DC-balanced data for this reason.
- **Fix:** new firmware detects the burst at the start of a press and **toggles** the LED, ignoring further activity for 400 ms.

## 3. After rewiring on shared 5V/GND: reading 0 even while pressing
- **Isolated with** `tools/rf315_diag`: D2 tested by touching 5V, then the transmitter's DATA wired straight to D2.
- **Cause:** the button was between **GND** and DATA, so the transmitter was never keyed.
- **Fix:** button moved to **5V** ↔ DATA, 10 kΩ kept from DATA to GND.

## 4. Signal arrived but the LED did not toggle
- **Measured:** 5–10 transitions per 20 ms window at a press.
- **Cause:** the threshold was 10, so presses were missed.
- **Fix:** `ACTIVE_MIN = 4`, `HIGH_PCT = 40`; antennas soldered for a stronger signal.

## 5. `expected '}' at end of input`
- **Cause:** the sketch was cut off when copied.
- **Fix:** open the `.ino` file directly instead of copy-pasting.
