# 📻 RF 315MHz Remote · ريموت لاسلكي 315MHz

**A one-button wireless remote: a transmitter with no microcontroller at all (button + FS1000A), and an Arduino Uno receiver that toggles an LED on every press.**

ريموت لاسلكي بزر واحد. المرسل ما بيه أي معالج، بس زر وموديول FS1000A، والمستقبل XY-MK-5V موصول على Arduino Uno، وكل ضغطة تبدّل حالة الـLED.

> **الحالة:** يشتغل ✅ · التطوير الجاي: رسائل بعنوان حتى ريموتك بس يتحكم بالمستقبل
> **Status:** Working ✅ · Next: addressed packets so only this remote controls the receiver

| | |
|---|---|
| 📡 **Link** | 315 MHz ASK/OOK · FS1000A → XY-MK-5V |
| 🔘 **Transmitter** | No MCU: button between 5V and DATA, 10 kΩ pull-down |
| 🧠 **Receiver** | Arduino Uno, burst detection + toggle, 400 ms lockout |
| 🔇 **Idle** | Receiver quiet at idle: 0–3 transitions per 50 ms (measured) |
| 🔧 **Role** | Design, wiring, firmware and debugging — **Hussein Alsaadi** |

![The finished build: transmitter plate (SEND) and receiver plate (RX)](docs/media/build-front.jpg)

---

## العرض · Demo

<img src="docs/media/demo.gif" width="320" alt="Each press toggles the blue LED on the RX plate">

Each press of the red button toggles the blue LED on the receiver plate. Full video with the Serial Monitor output: [`docs/media/demo.mp4`](docs/media/demo.mp4)

---

## كيف يشتغل · How it works

```mermaid
flowchart LR
  BTN["Push button<br/>5V → DATA"] --> TX["FS1000A<br/>315 MHz carrier"]
  TX -. air .-> RX["XY-MK-5V<br/>DATA → D2"]
  RX --> UNO["Arduino Uno<br/>burst detection"]
  UNO --> LED["LED on D8<br/>toggle per press"]
```

### الاكتشاف الأساسي · The key finding

The first firmware assumed the receiver outputs noise at idle and goes quiet when a carrier arrives, so it counted transitions to detect a signal. **The serial logs showed the opposite:**

| State | Measured on DATA |
|---|---|
| No transmission | Quiet: 0–3 transitions per 50 ms |
| Moment of the press | A short burst of activity |
| Button held | Back to quiet after ~40–50 ms |

The receiver's data slicer compares the signal to its own running average, so a **steady carrier fades out** and only the change is seen. The firmware was rewritten to detect the burst at the start of each press and toggle the LED. Details: [`docs/debugging.md`](docs/debugging.md)

```mermaid
flowchart TD
  S["Sample D2 for 20 ms"] --> C{"transitions ≥ 4<br/>or HIGH ≥ 40%?"}
  C -- no --> S
  C -- yes --> L{"400 ms since<br/>last activity?"}
  L -- yes --> T["Toggle LED"]
  L -- no --> H["Ignore (button held)"]
  T --> S
  H --> S
```

---

## الهاردوير · Hardware

| Part | Notes |
|---|---|
| Arduino Uno | Receiver controller, also powers both modules from 5V |
| FS1000A | 315 MHz ASK transmitter, DATA driven by the button |
| XY-MK-5V | 315 MHz receiver, DATA → D2 |
| Push button + 10 kΩ | Button 5V → DATA, resistor DATA → GND |
| LED + 220 Ω | Sinking: 5V → 220 Ω → LED → D8 (LOW = on) |
| Antennas | On ANT of both modules |
| 3D-printed plates | **SEND** plate (Uno, button, FS1000A) and **RX** plate (XY-MK-5V, LED) |

Full wiring: [`docs/wiring.md`](docs/wiring.md)

| | |
|---|---|
| ![Side view](docs/media/build-side.jpg) | ![SEND and RX plates](docs/media/build-plates.jpg) |

---

## الخط الزمني · Timeline

The build log lives in [`TIMELINE.md`](TIMELINE.md).

| Date | Milestone |
|---|---|
| 2026-12-06 | Parts, first wiring, first firmware (transition counting) |
| 2026-12-06 | Serial logs reveal burst-only behaviour → toggle firmware |
| 2026-12-08 | Final wiring on shared 5V/GND, sinking LED, threshold tuning ✅ |
| 2026-12-09 | Mounted on 3D-printed SEND / RX plates, demo video ✅ |
| next | Range test, addressed packets (RadioHead RH_ASK or HT12E/HT12D) |

---

## المستودع · Repository

```
├── firmware/
│   └── rf315_receiver/   # final receiver firmware (Arduino Uno)
├── tools/
│   └── rf315_diag/       # prints transitions and % HIGH per 20 ms window
├── docs/
│   ├── media/            # photos, demo video and GIF
│   ├── wiring.md
│   └── debugging.md      # what went wrong and how it was found
└── TIMELINE.md
```

---

## الحقوق · Rights

© 2026 Hussein Alsaadi. **All rights reserved.** This repository is published to showcase the work. It is **not** open source: no permission is granted to copy, modify, redistribute or use it commercially. See [LICENSE](LICENSE).

Contact: [GitHub @Alsaadi-Hussein](https://github.com/Alsaadi-Hussein)
