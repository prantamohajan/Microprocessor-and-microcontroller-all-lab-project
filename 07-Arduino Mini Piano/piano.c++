
/*
  Project: 8-Key Digital Mini Piano
  Board: Arduino Uno
  Notes: Sa Re Ga Ma Pa Dha Ni Sa
*/

const int BUZZER_PIN = 8;

// 8 Push Button Pins
const int buttons[8] = {
  2, 3, 4, 5, 6, 7, 9, 10
};

// Musical Notes - C Major Scale
const int notes[8] = {
  262,  // Sa - C4
  294,  // Re - D4
  330,  // Ga - E4
  349,  // Ma - F4
  392,  // Pa - G4
  440,  // Dha - A4
  494,  // Ni - B4
  523   // Sa - C5
};

void setup() {

  pinMode(BUZZER_PIN, OUTPUT);

  for (int i = 0; i < 8; i++) {
    pinMode(buttons[i], INPUT_PULLUP);
  }

}

void loop() {

  bool playing = false;

  for (int i = 0; i < 8; i++) {

    if (digitalRead(buttons[i]) == LOW) {

      tone(BUZZER_PIN, notes[i]);

      playing = true;
      break;

    }

  }

  if (!playing) {
    noTone(BUZZER_PIN);
  }

}
