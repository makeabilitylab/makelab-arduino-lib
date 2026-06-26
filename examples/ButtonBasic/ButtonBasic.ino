/**
 * Reads a debounced push button with the Button class and prints
 * press / release events to the Serial Monitor.
 *
 * Demonstrates:
 *  - Button with internal pull-up (active-low wiring)
 *  - Calling read() once per loop(), then querying isPressed() / didStateChange()
 *
 * Requires:
 *  - Makeability Lab library (Button.hpp)
 *  - A momentary push button from pin 2 to GND
 *
 * Wiring: one leg of the button to pin 2, the other leg to GND. The internal
 * pull-up (on by default) makes the pin read HIGH when released and LOW when
 * pressed; the Button class normalizes that so "pressed" always means pressed.
 *
 * By Professor Jon E. Froehlich
 * Director, Makeability Lab: https://makeabilitylab.cs.washington.edu/
 * Physical Computing Textbook: https://makeabilitylab.github.io/physcomp/
 */
#include <Button.hpp>

const int BUTTON_PIN = 2;

// 25 ms debounce, internal pull-up, active-low (all defaults)
Button _button(BUTTON_PIN);

void setup() {
  Serial.begin(9600);
  _button.begin();  // must call before read()
  Serial.println("Press the button...");
}

void loop() {
  // read() samples the pin and updates the debounced state. Call it once
  // per loop, then use the query methods (isPressed/didStateChange) below.
  _button.read();

  // Only print on a transition (press or release), not every loop
  if (_button.didStateChange()) {
    if (_button.isPressed()) {
      Serial.println("Button pressed");
    } else {
      Serial.println("Button released");
    }
  }
}
