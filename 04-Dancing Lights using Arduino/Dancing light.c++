const int SOUND_OUT_PIN = 2;         
const int LED_PINS[4] = {3, 5, 6, 9};    

int stepIndex = 0;
unsigned long lastBeatTime = 0;
unsigned long lastDecayTime = 0;
int lastSensorState = HIGH;

void setLedMask(uint8_t mask) {
  for (int i = 0; i < 4; i++) {
    digitalWrite(LED_PINS[i], (mask & (1 << i)) ? HIGH : LOW);
  }
}

void setup() {
  pinMode(SOUND_OUT_PIN, INPUT);
  for (int i = 0; i < 4; i++) {
    pinMode(LED_PINS[i], OUTPUT);
    digitalWrite(LED_PINS[i], LOW);
  }
}

void loop() {
  unsigned long now = millis();
  int sensorState = digitalRead(SOUND_OUT_PIN);

  if (sensorState == LOW && lastSensorState == HIGH && (now - lastBeatTime > 45)) {
    lastBeatTime = now;

    const uint8_t patterns[] = {
      0b0001,
      0b0011,
      0b0111,
      0b1111,
      0b1010,
      0b0101
    };
    const int totalPatterns = sizeof(patterns) / sizeof(patterns[0]);

    setLedMask(patterns[stepIndex % totalPatterns]);
    stepIndex++;
  }

  lastSensorState = sensorState;
  if (now - lastBeatTime > 140 && now - lastDecayTime > 60) {
    lastDecayTime = now;
    for (int i = 3; i >= 0; i--) {
      if (digitalRead(LED_PINS[i]) == HIGH) {
        digitalWrite(LED_PINS[i], LOW);
        break;
      }
    }
  }
}