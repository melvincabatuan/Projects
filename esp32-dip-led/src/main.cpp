#include <Arduino.h>

const int SWITCHES[4] = {32, 33, 25, 26};  // bit 0 to bit 3
const int LEDS[4] = {16, 17, 18, 19};      // bit 0 to bit 3

int lastValue = -1;

void setup() {
  Serial.begin(115200);

  for (int i = 0; i < 4; i++) {
    pinMode(SWITCHES[i], INPUT_PULLUP);
    pinMode(LEDS[i], OUTPUT);
  }
}

void loop() {
  int value = 0;

  for (int i = 0; i < 4; i++) {
    bool on = digitalRead(SWITCHES[i]) == LOW;

    digitalWrite(LEDS[i], on);

    if (on) {
      value |= (1 << i);
    }
  }

  if (value != lastValue) {
    lastValue = value;

    Serial.printf(
      "Binary %d%d%d%d = decimal %d = hex 0x%X\n",
      bitRead(value, 3),
      bitRead(value, 2),
      bitRead(value, 1),
      bitRead(value, 0),
      value,
      value
    );
  }

  delay(20);
}
