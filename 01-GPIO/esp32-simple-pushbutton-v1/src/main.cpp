#include <Arduino.h>

const int LED = 18;
const int BUTTON = 4;
const unsigned long DEBOUNCE_MS = 50;

bool ledOn = false;
int stableState = HIGH;             // accepted button state
int lastReading = HIGH;             // last raw reading
unsigned long lastChange = 0;

void setup() {
  Serial.begin(115200);
  pinMode(LED, OUTPUT);
  pinMode(BUTTON, INPUT_PULLUP);    // released = HIGH, pressed = LOW
}

void loop() {
  int reading = digitalRead(BUTTON);
  if (reading != lastReading) {     // the contact moved: restart the timer
    lastReading = reading;
    lastChange = millis();
  }
  if (reading != stableState && millis() - lastChange >= DEBOUNCE_MS) {
    stableState = reading;
    if (stableState == LOW) {       // act once per press
      ledOn = !ledOn;
      digitalWrite(LED, ledOn);
      Serial.println(ledOn ? "LED ON" : "LED OFF");
    }
  }
}