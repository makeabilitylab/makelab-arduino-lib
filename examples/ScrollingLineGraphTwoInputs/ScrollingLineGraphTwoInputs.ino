/**
 * Plots two analog inputs (A0 and A1) as a scrolling multi-series graph on an
 * OLED using ScrollingLineGraphMultiValue. Each series uses its own symbol.
 *
 * Demonstrates:
 *  - ScrollingLineGraphMultiValue with two data series
 *  - Per-series point symbols (PointSymbol::CIRCLE, PointSymbol::SQUARE)
 *  - Auto-scaling Y-axis across both series
 *
 * Requires:
 *  - Makeability Lab library (ScrollingLineGraphMultiValue.hpp)
 *  - Adafruit SSD1306 and GFX libraries
 *  - A 128x64 SSD1306 OLED on I2C, and sensors/potentiometers on A0 and A1
 *
 * By Professor Jon E. Froehlich
 * Director, Makeability Lab: https://makeabilitylab.cs.washington.edu/
 * Physical Computing Textbook: https://makeabilitylab.github.io/physcomp/
 */
#include <Wire.h>
#include <SPI.h>
#include <ScrollingLineGraphMultiValue.hpp>

#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128 // OLED display width, in pixels
#define SCREEN_HEIGHT 64 // OLED display height, in pixels

#define OLED_RESET     -1 // Reset pin # (or -1 if sharing Arduino reset pin)
Adafruit_SSD1306 _display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

const int DELAY_LOOP_MS = 5;

// One symbol per data series (scoped because PointSymbol is an enum class)
PointSymbol _symbols[] = { PointSymbol::CIRCLE, PointSymbol::SQUARE };
ScrollingLineGraphMultiValue _graph(2, _symbols);

void setup() {
  Serial.begin(9600);

  // SSD1306_SWITCHCAPVCC = generate display voltage from 3.3V internally
  if (!_display.begin(SSD1306_SWITCHCAPVCC, 0x3D)) { // Address 0x3D for 128x64
    Serial.println(F("SSD1306 allocation failed"));
    for (;;); // Don't proceed, loop forever
  }
  _display.clearDisplay();
}

void loop() {
  // Feed each series its own new sample per frame (index 0 and index 1).
  // The graph auto-scales its Y-axis to fit whichever series is largest.
  _graph.addData(0, analogRead(A0));  // series 0 -> circles
  _graph.addData(1, analogRead(A1));  // series 1 -> squares

  // Standard OLED redraw cycle: clear the buffer, draw both series into it,
  // then push the whole frame to the screen at once.
  _display.clearDisplay();
  _graph.draw(_display);
  _display.display();

  delay(DELAY_LOOP_MS);
}
