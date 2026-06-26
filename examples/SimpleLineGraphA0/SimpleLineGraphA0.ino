/**
 * Graphs a single analog input (A0) on an OLED using SimpleLineGraph.
 *
 * SimpleLineGraph is the simplest, non-scrolling graph: it fills the screen
 * left to right, then clears and restarts at x=0. Because the drawing persists
 * on screen between frames, this sketch does NOT call display.clearDisplay()
 * in loop() — doing so would erase the graph.
 *
 * Demonstrates:
 *  - SimpleLineGraph (non-scrolling, "sweep" style)
 *  - Mapping an analog reading onto the graph height
 *
 * Requires:
 *  - Makeability Lab library (SimpleLineGraph.hpp)
 *  - Adafruit SSD1306 and GFX libraries
 *  - A 128x64 SSD1306 OLED on I2C, and a sensor/potentiometer on A0
 *
 * For a scrolling version, see the ScrollingLineGraph class.
 *
 * By Professor Jon E. Froehlich
 * Director, Makeability Lab: https://makeabilitylab.cs.washington.edu/
 * Physical Computing Textbook: https://makeabilitylab.github.io/physcomp/
 */
#include <Wire.h>
#include <SPI.h>
#include <SimpleLineGraph.hpp>

#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128 // OLED display width, in pixels
#define SCREEN_HEIGHT 64 // OLED display height, in pixels

// Declaration for an SSD1306 display connected to I2C (SDA, SCL pins)
#define OLED_RESET     -1 // Reset pin # (or -1 if sharing Arduino reset pin)
Adafruit_SSD1306 _display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

const int ANALOG_INPUT_PIN = A0;
const int DELAY_LOOP_MS = 5; // slow down how often we read and plot

SimpleLineGraph _graph(SCREEN_WIDTH, SCREEN_HEIGHT);

void setup() {
  Serial.begin(9600);

  // SSD1306_SWITCHCAPVCC = generate display voltage from 3.3V internally
  if (!_display.begin(SSD1306_SWITCHCAPVCC, 0x3D)) { // Address 0x3D for 128x64
    Serial.println(F("SSD1306 allocation failed"));
    for (;;); // Don't proceed, loop forever
  }

  _display.clearDisplay();
  _display.display();

  // analogRead() returns 0–1023 on an Uno, which is SimpleLineGraph's default
  // range, so we don't need to call setMinMaxValue() here.
}

void loop() {
  // Draw one bar for the current reading and advance the pen.
  // Note: no clearDisplay() — the graph persists until it wraps at the edge.
  _graph.addValue(_display, analogRead(ANALOG_INPUT_PIN));
  _display.display();

  delay(DELAY_LOOP_MS);
}
