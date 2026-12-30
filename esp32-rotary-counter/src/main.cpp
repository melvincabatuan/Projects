#include <Arduino.h>

const int CLK_PIN = 18;
const int DT_PIN = 19;
const int SW_PIN = 5;

int count = 0;

int lastClk = HIGH;
int lastSw = HIGH;

void setup() {
  Serial.begin(115200);

  pinMode(CLK_PIN, INPUT_PULLUP);
  pinMode(DT_PIN, INPUT_PULLUP);
  pinMode(SW_PIN, INPUT_PULLUP);

  Serial.println("Count: 0");
}

void loop() {
  // Read encoder clock signal
  int clk = digitalRead(CLK_PIN);

  // Detect falling edge of CLK
  if (clk == LOW && lastClk == HIGH) {

    // Determine direction using DT
    if (digitalRead(DT_PIN) == HIGH) {
      count++;  // Clockwise
    } else {
      count--;  // Counterclockwise
    }

    Serial.printf("Count: %d\n", count);
  }

  lastClk = clk;

  // Read encoder pushbutton
  int sw = digitalRead(SW_PIN);

  // Detect button press
  if (sw == LOW && lastSw == HIGH) {
    count = 0;
    Serial.println("Count: 0 (reset)");
  }

  lastSw = sw;

  delay(1);
}