#include <Arduino.h>

// Arduino Uno / ATmega328P
// Pushbutton: D2 (PD2)
// LED:        D8 (PB0)

const uint8_t BUTTON_MASK = (1 << PD2);
const uint8_t LED_MASK = (1 << PB0);

void setup() {

  // Configure D2 as input
  DDRD &= ~BUTTON_MASK;

  // Enable internal pull-up resistor on D2
  PORTD |= BUTTON_MASK;

  // Configure D8 as output
  DDRB |= LED_MASK;
}

void loop() {

  // Read button: LOW means pressed
  if ((PIND & BUTTON_MASK) == 0) {

    // Turn LED ON
    PORTB |= LED_MASK;

  } else {

    // Turn LED OFF
    PORTB &= ~LED_MASK;
  }
}