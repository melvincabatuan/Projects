#include <Arduino.h>

// ESP32 Traffic Light with Pedestrian Request

const int RED = 18;
const int YELLOW = 19;
const int GREEN = 21;
const int BUTTON = 25;

// Traffic light states
enum State {
  GO,
  CAUTION,
  STOP
};

State state = GO;

unsigned long stateStart = 0;
bool walkRequest = false;

// Change the traffic light state
void enterState(State next) {

  state = next;
  stateStart = millis();

  // Turn on only the LED corresponding to the current state
  digitalWrite(GREEN, state == GO);
  digitalWrite(YELLOW, state == CAUTION);
  digitalWrite(RED, state == STOP);

  // Report the current state
  if (state == GO) {
    Serial.println("GREEN: go");
  }

  if (state == CAUTION) {
    Serial.println("YELLOW: caution");
  }

  if (state == STOP) {
    Serial.println("RED: stop, pedestrians may cross");
  }
}

void setup() {

  Serial.begin(115200);
  Serial.println("ESP32 Traffic Light");

  pinMode(RED, OUTPUT);
  pinMode(YELLOW, OUTPUT);
  pinMode(GREEN, OUTPUT);

  pinMode(BUTTON, INPUT_PULLUP);

  // Start with the green light
  enterState(GO);
}

void loop() {

  unsigned long elapsed = millis() - stateStart;

  // Accept pedestrian requests only during GREEN
  if (state == GO &&
      digitalRead(BUTTON) == LOW &&
      !walkRequest) {

    walkRequest = true;
    Serial.println("Walk request saved");
  }

  // State machine
  switch (state) {

    case GO:
      // Normal green duration: 8 seconds
      // With a request: green ends after 3 seconds total
      if (elapsed >= 8000 ||
          (walkRequest && elapsed >= 3000)) {

        enterState(CAUTION);
      }
      break;

    case CAUTION:
      // Yellow duration: 2 seconds
      if (elapsed >= 2000) {
        enterState(STOP);
      }
      break;

    case STOP:
      // Red duration: 5 seconds
      if (elapsed >= 5000) {

        walkRequest = false;
        enterState(GO);
      }
      break;
  }
}