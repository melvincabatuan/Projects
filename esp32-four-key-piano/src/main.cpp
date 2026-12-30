#include <Arduino.h>

const int KEYS[4] = {32, 33, 25, 26};

const int NOTES[4] = {262, 294, 330, 392};
// C4, D4, E4, G4

const char* NAMES[4] = {"C4", "D4", "E4", "G4"};

const int BUZZER = 18;

int playing = -1;

void setup() {
  Serial.begin(115200);

  for (int pin : KEYS) {
    pinMode(pin, INPUT_PULLUP);
  }

  pinMode(BUZZER, OUTPUT);
}

void loop() {
  int pressed = -1;

  for (int i = 0; i < 4; i++) {
    if (digitalRead(KEYS[i]) == LOW) {
      pressed = i;
      break;
    }
  }

  if (pressed != playing) {
    playing = pressed;

    if (playing >= 0) {
      tone(BUZZER, NOTES[playing]);

      Serial.printf("%s: %d Hz\n",
                    NAMES[playing],
                    NOTES[playing]);
    } else {
      noTone(BUZZER);
    }
  }

  delay(20);
}