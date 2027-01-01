
const int BUTTON_PIN = 2;
const int LED_PIN = 13;
const int BUZZER_PIN = 8;

int lastButtonState = HIGH;

void setup() {
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  pinMode(LED_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
}

void loop() {

  int buttonState = digitalRead(BUTTON_PIN);

  if (buttonState == LOW && lastButtonState == HIGH) {

    digitalWrite(LED_PIN, HIGH);

    // First Doorbell Tone
    tone(BUZZER_PIN, 784);
    delay(350);

    noTone(BUZZER_PIN);
    delay(100);

    // Second Doorbell Tone
    tone(BUZZER_PIN, 523);
    delay(600);

    noTone(BUZZER_PIN);

    digitalWrite(LED_PIN, LOW);
  }

  lastButtonState = buttonState;
}
