/**
 * Smooths a noisy analog input with MovingAverageFilter and prints the raw
 * and smoothed values to the Serial Monitor (and Serial Plotter).
 *
 * Demonstrates:
 *  - MovingAverageFilter with a fixed window size
 *  - Comparing raw vs. smoothed readings
 *
 * Requires:
 *  - Makeability Lab library (MovingAverageFilter.hpp)
 *  - A sensor or potentiometer on A0
 *
 * Tip: open Tools -> Serial Plotter to see the two traces side by side.
 *
 * By Professor Jon E. Froehlich
 * Director, Makeability Lab: https://makeabilitylab.cs.washington.edu/
 * Physical Computing Textbook: https://makeabilitylab.github.io/physcomp/
 */
#include <MovingAverageFilter.hpp>

const int ANALOG_INPUT_PIN = A0;

MovingAverageFilter _filter(10);  // 10-sample window

void setup() {
  Serial.begin(9600);
}

void loop() {
  int raw = analogRead(ANALOG_INPUT_PIN);

  // Add the new reading to the rolling window; getAverage() now reflects it
  _filter.add(raw);

  // Print "raw <tab> smoothed" — two traces for the Serial Plotter
  Serial.print(raw);
  Serial.print('\t');
  Serial.println(_filter.getAverage());

  delay(20);
}
