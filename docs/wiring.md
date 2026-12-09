# Wiring · التوصيل

Everything runs from the Arduino Uno's **5V** and **GND**.

```mermaid
flowchart LR
  subgraph TXS["Transmitter side (no MCU)"]
    BTN["Push button"]
    R10["10 kΩ"]
    TX["FS1000A"]
  end
  subgraph RXS["Receiver side"]
    RX["XY-MK-5V"]
    UNO["Arduino Uno"]
    R220["220 Ω"]
    LED["LED"]
  end
  V5(["5V"]) --> BTN --> TX
  TX -. 315 MHz .-> RX
  RX -- DATA --> UNO
  V5 --> R220 --> LED -- "cathode → D8" --> UNO
  R10 --- GND(["GND"])
```

## Transmitter · المرسل

| From | To | Note |
|---|---|---|
| 5V | FS1000A VCC | |
| GND | FS1000A GND | |
| 5V | Button, one leg | |
| Button, other leg | FS1000A DATA | Press = transmit |
| 10 kΩ | DATA → GND | Keeps DATA low when released |
| Antenna | ANT | |

> ⚠️ The button must go between **5V** and DATA. Wired to GND by mistake, the transmitter never sends (this happened during the build).

## Receiver · المستقبل

| From | To | Note |
|---|---|---|
| 5V | XY-MK-5V VCC | 5V only |
| GND | XY-MK-5V GND | |
| XY-MK-5V DATA | **D2** | Either of the two middle DATA pins |
| 5V → 220 Ω | LED long leg (anode) | |
| LED short leg (cathode) | **D8** | Sinking: `LOW` = on |
| Antenna | ANT | |

> ⚠️ Never use **D0 / D1**: they carry the USB serial link. A wire there lights the RX LED, garbles the Serial Monitor and reads as zero (this also happened during the build).
