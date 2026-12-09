// RF 315MHz remote - receiver diagnostic
// Prints, every 20 ms window: <transitions> TAB <% of time HIGH>
// Use it with the Serial Monitor (115200) or the Serial Plotter to see
// what the XY-MK-5V DATA pin does at idle and at the moment of a press.

const byte RX_PIN = 2;
const unsigned int WINDOW_MS = 20;

void setup() {
  Serial.begin(115200);
  pinMode(RX_PIN, INPUT);
  Serial.println(F("diag"));
}

void loop() {
  unsigned int changes = 0;
  unsigned long samples = 0, highs = 0;
  byte last = digitalRead(RX_PIN);
  unsigned long start = millis();
  while (millis() - start < WINDOW_MS) {
    byte v = digitalRead(RX_PIN);
    if (v != last) { changes++; last = v; }
    if (v) highs++;
    samples++;
  }
  Serial.print(changes);
  Serial.print('\t');
  Serial.println(samples ? (highs * 100UL) / samples : 0);
}
