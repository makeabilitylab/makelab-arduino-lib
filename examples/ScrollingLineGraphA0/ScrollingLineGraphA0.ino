/**
 * Plots a single analog input (A0) as a real-time scrolling line graph
 * on an OLED using ScrollingLineGraph.
 *
 * Demonstrates:
 *  - ScrollingLineGraph with an auto-scaling Y-axis and a data label
 *  - The redraw-every-frame pattern (clearDisplay -> draw -> display)
 *
 * Requires:
 *  - Makeability Lab library (ScrollingLineGraph.hpp)
 *  - Adafruit SSD1306 and GFX libraries
 *  - A 128x64 SSD1306 OLED on I2C, and a sensor/potentiometer on A0
 *
 * For the simplest non-scrolling version, see the SimpleLineGraph example.
 *
 * By Professor Jon E. Froehlich
 * Director, Makeability Lab: https://makeabilitylab.cs.washington.edu/
 * Physical Computing Textbook: https://makeabilitylab.github.io/physcomp/
 */
#include <Wire.h>
#include <SPI.h>
#include <ScrollingLineGraph.hpp>

#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128 // OLED display width, in pixels
#define SCREEN_HEIGHT 64 // OLED display height, in pixels

#define OLED_RESET     -1 // Reset pin # (or -1 if sharing Arduino reset pin)
Adafruit_SSD1306 _display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

const int ANALOG_INPUT_PIN = A0;
const int DELAY_LOOP_MS = 5;

ScrollingLineGraph _graph(SCREEN_WIDTH, SCREEN_HEIGHT);

void setup() {
  Serial.begin(9600);

  // SSD1306_SWITCHCAPVCC = generate display voltage from 3.3V internally
  if (!_display.begin(SSD1306_SWITCHCAPVCC, 0x3D)) { // Address 0x3D for 128x64
    Serial.println(F("SSD1306 allocation failed"));
    for (;;); // Don't proceed, loop forever
  }
  _display.clearDisplay();

  // The label is shown in the on-screen legend next to the latest value
  _graph.setDataLabel("A0");
}

void loop() {
  // Feed the graph one new sample per frame; it keeps a rolling history
  // and scrolls older values off the left edge.
  _graph.addData(analogRead(ANALOG_INPUT_PIN));

  // Standard OLED redraw cycle: clear the in-memory buffer, draw the whole
  // graph into it, then push the buffer to the screen in one shot. A scrolling
  // graph must redraw every frame (unlike SimpleLineGraph, which persists).
  _display.clearDisplay();
  _graph.draw(_display);
  _display.display();

  delay(DELAY_LOOP_MS);  // pace the scroll so it's readable
}
