// RF 315MHz remote - receiver side
// Wiring (everything on the Arduino 5V / GND):
//   XY-MK-5V: VCC -> 5V, GND -> GND, DATA -> D2
//   LED (sinking): 5V -> 220 ohm -> LED long leg, LED short leg -> D8
//   FS1000A: VCC -> 5V, GND -> GND, button between 5V and DATA, 10k DATA -> GND
// Behaviour: every button press toggles the LED.
// Note: never connect anything to D0 / D1 (USB serial).

const byte RX_PIN  = 2;               // receiver DATA
const byte LED_PIN = 8;               // LED cathode (short leg)

const unsigned int  WINDOW_MS  = 20;  // length of one sampling window
const unsigned int  ACTIVE_MIN = 4;   // transitions that count as a press (press gives 5-10, idle 0-1)
const byte          HIGH_PCT   = 40;  // or: output HIGH for this % of the window
const unsigned long LOCKOUT_MS = 400; // ignore the signal after each press

// Sinking LED: LOW turns it on, HIGH turns it off
const byte LED_ON_LEVEL  = LOW;
const byte LED_OFF_LEVEL = HIGH;

bool ledOn = false;
unsigned long lastActive = 0;

void setLed(bool on) {
  digitalWrite(LED_PIN, on ? LED_ON_LEVEL : LED_OFF_LEVEL);
}

// Samples RX_PIN for WINDOW_MS, returns transitions and % of time HIGH
void sampleWindow(unsigned int &changes, unsigned int &highPct) {
  unsigned long samples = 0, highs = 0;
  changes = 0;
  byte last = digitalRead(RX_PIN);
  unsigned long start = millis();
  while (millis() - start < WINDOW_MS) {
    byte v = digitalRead(RX_PIN);
    if (v != last) { changes++; last = v; }
    if (v) highs++;
    samples++;
  }
  highPct = samples ? (highs * 100UL) / samples : 0;
}

void setup() {
  pinMode(RX_PIN, INPUT);
  pinMode(LED_PIN, OUTPUT);
  setLed(false);                      // start with the LED off
  Serial.begin(115200);
  Serial.println(F("ready"));
}

void loop() {
  unsigned int changes, highPct;
  sampleWindow(changes, highPct);

  bool active = (changes >= ACTIVE_MIN) || (highPct >= HIGH_PCT);

  if (active) {
    if (millis() - lastActive > LOCKOUT_MS) {
      ledOn = !ledOn;
      setLed(ledOn);
      Serial.print(F("PRESS  changes="));
      Serial.print(changes);
      Serial.print(F("  high%="));
      Serial.print(highPct);
      Serial.print(F("  LED="));
      Serial.println(ledOn ? F("ON") : F("OFF"));
    }
    lastActive = millis();            // holding the button does not toggle again
  }
}
