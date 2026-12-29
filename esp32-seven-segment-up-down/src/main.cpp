#include <Arduino.h>

const int SEGMENTS[7] = {23, 22, 21, 19, 18, 5, 17};   // a, b, c, d, e, f, g
const int BUTTONS[3] = {32, 33, 25};                   // up, down, reset

// One byte per digit. Bit 0 is segment a, bit 6 is segment g.
const byte DIGITS[10] = {
  0b0111111, 0b0000110, 0b1011011, 0b1001111, 0b1100110,
  0b1101101, 0b1111101, 0b0000111, 0b1111111, 0b1101111
};

int count = 0;
int lastState[3] = {HIGH, HIGH, HIGH};

void showDigit(int n) {
  for (int i = 0; i < 7; i++) {
    digitalWrite(SEGMENTS[i], bitRead(DIGITS[n], i));
  }
  Serial.printf("Count: %d\n", n);
}

void setup() {
  Serial.begin(115200);
  for (int pin : SEGMENTS) pinMode(pin, OUTPUT);
  for (int pin : BUTTONS) pinMode(pin, INPUT_PULLUP);
  showDigit(count);
}

void loop() {
  for (int i = 0; i < 3; i++) {
    int reading = digitalRead(BUTTONS[i]);
    if (reading == LOW && lastState[i] == HIGH) {      // new press
      if (i == 0) count = (count + 1) % 10;
      if (i == 1) count = (count + 9) % 10;
      if (i == 2) count = 0;
      showDigit(count);
    }
    lastState[i] = reading;
  }
  delay(20);                                           // simple debounce
}