/**
 * @file SimpleLineGraph.hpp
 * @brief The simplest possible line graph for monochrome OLEDs: a
 * non-scrolling graph that fills left to right and restarts at x=0.
 *
 * Unlike ScrollingLineGraph, this class keeps NO history buffer. Each value
 * is drawn immediately as a vertical bar, and the pixels stay on the screen
 * until the pen reaches the right edge — at which point the graph area is
 * cleared and drawing restarts from the left. The OLED's framebuffer itself
 * is the "memory," so the class needs almost no state of its own.
 *
 * This makes it a great first graph for students: there is no circular buffer,
 * no auto-scaling, and no per-frame redraw to reason about.
 *
 * @note Because the graph persists on screen between frames, you must NOT call
 *       display.clearDisplay() in your loop() — that would erase the graph.
 *       This is the opposite of ScrollingLineGraph, which redraws every frame.
 *       (See the usage example below.)
 *
 * @note For a graph that scrolls instead of restarting, see ScrollingLineGraph.hpp.
 *
 * @section usage Usage Example
 * @code
 *   SimpleLineGraph graph(128, 64);  // width, height in pixels
 *
 *   void loop() {
 *     // Draws one bar and advances the pen. No clearDisplay() here!
 *     graph.addValue(display, analogRead(A0));
 *     display.display();
 *     delay(5);
 *   }
 * @endcode
 *
 * @author Jon E. Froehlich
 *
 * Learn more in the Physical Computing textbook:
 *  - OLED displays: https://makeabilitylab.github.io/physcomp/advancedio/oled.html
 *
 * By Professor Jon E. Froehlich
 * Director, Makeability Lab: https://makeabilitylab.cs.washington.edu/
 * Physical Computing Textbook: https://makeabilitylab.github.io/physcomp/
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include <Arduino.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

class SimpleLineGraph {
  protected:
    int _xGraph;        ///< X origin of the graph area in pixels
    int _yGraph;        ///< Y origin of the graph area in pixels
    int _widthGraph;    ///< Width of the graph area in pixels
    int _heightGraph;   ///< Height of the graph area in pixels

    int _xPos;          ///< Current horizontal pen position (the only "state")

    int _minValue = 0;     ///< Input value that maps to the bottom of the graph
    int _maxValue = 1023;  ///< Input value that maps to the top of the graph

  public:
    /**
     * @brief Construct a full-area graph at the top-left of the display.
     * @param graphWidth  Width of the graph in pixels (e.g., 128)
     * @param graphHeight Height of the graph in pixels (e.g., 64)
     */
    SimpleLineGraph(int graphWidth, int graphHeight)
      : SimpleLineGraph(0, 0, graphWidth, graphHeight) {
      // purposefully empty
    }

    /**
     * @brief Construct a graph at a given location and size.
     * @param xGraph      X origin (top-left) in pixels
     * @param yGraph      Y origin (top-left) in pixels
     * @param graphWidth  Width of the graph in pixels
     * @param graphHeight Height of the graph in pixels
     */
    SimpleLineGraph(int xGraph, int yGraph, int graphWidth, int graphHeight) {
      _xGraph = xGraph;
      _yGraph = yGraph;
      _widthGraph = graphWidth;
      _heightGraph = graphHeight;
      _xPos = xGraph;
    }

    /**
     * @brief Set the range of input values that map onto the graph height.
     *
     * Values are clamped to this range by Arduino's map(). Defaults to
     * 0–1023 (a 10-bit ADC, like analogRead() on an Arduino Uno).
     *
     * @param minValue Value drawn at the bottom of the graph
     * @param maxValue Value drawn at the top of the graph
     */
    void setMinMaxValue(int minValue, int maxValue) {
      _minValue = min(minValue, maxValue);
      _maxValue = max(minValue, maxValue);
    }

    int getMinValue() const { return _minValue; }

    int getMaxValue() const { return _maxValue; }

    /**
     * @brief Plot one value as a vertical bar and advance the pen.
     *
     * Draws immediately to the display — there is no separate draw() call.
     * When the pen reaches the right edge, the graph area is cleared and
     * drawing restarts from the left (a non-scrolling, "sweep" graph).
     *
     * @param disp  The Adafruit_SSD1306 display to draw on
     * @param value The value to plot (clamped to [getMinValue(), getMaxValue()])
     */
    void addValue(Adafruit_SSD1306& disp, int value) {
      // If the pen has reached the right edge, clear the graph area and
      // start over at the left. We clear only our own rectangle (not the
      // whole display) so an optional status bar or label elsewhere survives.
      if (_xPos >= _xGraph + _widthGraph) {
        disp.fillRect(_xGraph, _yGraph, _widthGraph, _heightGraph, SSD1306_BLACK);
        _xPos = _xGraph;
      }

      // Map the value to a bar height, then draw the bar from the baseline up.
      int barHeight = map(value, _minValue, _maxValue, 0, _heightGraph);
      int yTop = _yGraph + _heightGraph - barHeight;

      // drawFastVLine is the optimized vertical-line primitive (no angular math).
      // https://learn.adafruit.com/adafruit-gfx-graphics-library/graphics-primitives#drawing-lines-2002778-4
      disp.drawFastVLine(_xPos, yTop, barHeight, SSD1306_WHITE);

      _xPos++;
    }

    /**
     * @brief Get the current horizontal pen position (next column to draw).
     * @return int The current x position in pixels
     */
    int getCurrentX() const { return _xPos; }

    /**
     * @brief Get the width of the graph
     * @return int Width of the graph in pixels
     */
    int getWidth() const { return _widthGraph; }

    /**
     * @brief Get the height of the graph
     * @return int Height of the graph in pixels
     */
    int getHeight() const { return _heightGraph; }

    /**
     * @brief Get the left (x) location of the graph
     * @return int The left location of the graph
     */
    int getLeft() const { return _xGraph; }

    /**
     * @brief Get the right (x) location of the graph
     * @return int The right location (x) of the graph
     */
    int getRight() const { return _xGraph + _widthGraph; }

    /**
     * @brief Get the bottom of the graph (y)
     * @return int
     */
    int getBottom() const { return _yGraph + _heightGraph; }

    /**
     * @brief Get the top of the graph
     * @return int
     */
    int getTop() const { return _yGraph; }
};
