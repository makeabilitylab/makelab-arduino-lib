/**
 * Matches an RGB value to the nearest named color in a palette using
 * ColorName and mean squared error.
 *
 * Demonstrates:
 *  - Building a palette of ColorName entries
 *  - ColorName::getClosestColorName() to map an RGB reading to a name
 *
 * Requires:
 *  - Makeability Lab library (ColorName.hpp)
 *
 * This sketch uses a hard-coded RGB value to stand in for a sensor reading.
 * With a color sensor (e.g., a TCS34725), you would pass the sensor's red,
 * green, and blue values into getClosestColorName() instead.
 *
 * By Professor Jon E. Froehlich
 * Director, Makeability Lab: https://makeabilitylab.cs.washington.edu/
 * Physical Computing Textbook: https://makeabilitylab.github.io/physcomp/
 */
#include <ColorName.hpp>

ColorName _palette[] = {
  ColorName("Red",    255, 0,   0),
  ColorName("Green",  0,   255, 0),
  ColorName("Blue",   0,   0,   255),
  ColorName("Yellow", 255, 255, 0),
  ColorName("White",  255, 255, 255),
  ColorName("Black",  0,   0,   0),
};
const int NUM_COLORS = sizeof(_palette) / sizeof(_palette[0]);

void setup() {
  Serial.begin(9600);

  // Pretend this is a reading from a color sensor
  byte red = 240, green = 20, blue = 30;

  ColorName* match = ColorName::getClosestColorName(_palette, NUM_COLORS,
                                                    red, green, blue);

  Serial.print("Closest color to (");
  Serial.print(red);   Serial.print(", ");
  Serial.print(green); Serial.print(", ");
  Serial.print(blue);  Serial.print("): ");
  Serial.println(match->getName());  // expect "Red"
}

void loop() {
}
