/**
 * Draws a bouncing ball on the OLED display using the Shape library.
 *
 * Demonstrates:
 *  - Creating a Ball (or Circle) with setSpeed() and update()
 *  - Boundary detection with isOutOfBoundsX() and isOutOfBoundsY()
 *  - forceInside() to clamp position
 *
 * Requires:
 *  - Makeability Lab library (Shape.hpp)
 *  - Adafruit SSD1306 and GFX libraries
 *
 * Adafruit GFX Library:
 * https://learn.adafruit.com/adafruit-gfx-graphics-library/overview
 *
 * Adafruit OLED tutorials:
 * https://learn.adafruit.com/monochrome-oled-breakouts
 *
 * Makeability Lab OLED lesson:
 * https://makeabilitylab.github.io/physcomp/advancedio/oled.html
 *
 * By Professor Jon E. Froehlich
 * Director, Makeability Lab: https://makeabilitylab.cs.washington.edu/
 * Physical Computing Textbook: https://makeabilitylab.github.io/physcomp/
 */

#include <Wire.h>
#include <SPI.h>
#include <Shape.hpp>

#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128 // OLED display width, in pixels
#define SCREEN_HEIGHT 64 // OLED display height, in pixels

// Declaration for an SSD1306 display connected to I2C (SDA, SCL pins)
#define OLED_RESET     -1 // Reset pin # (or -1 if sharing Arduino reset pin)
Adafruit_SSD1306 _display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

const int DELAY_LOOP_MS = 5;

// Initialize ball at position (20, 20) with radius 5
Ball _ball(20, 20, 5);

// for tracking fps
float _fps = 0;
unsigned long _frameCount = 0;
unsigned long _fpsStartTimeStamp = 0;

// status bar
const bool _drawStatusBar = true; // change to show/hide status bar

void setup() {
  Serial.begin(9600);
  initializeOledAndShowStartupScreen();

  // Gets a random long between min and max - 1
  // https://www.arduino.cc/reference/en/language/functions/random-numbers/random/
  int xSpeed = random(1, 4);
  int ySpeed = random(1, 4);
  _ball.setSpeed(xSpeed, ySpeed);

  _fpsStartTimeStamp = millis();
}

void loop() {

  _display.clearDisplay();

  if (_drawStatusBar) {
    drawStatusBar();
  }

  calcFrameRate();

  // Update ball based on speed and location
  _ball.update();

  // Check if ball has hit the screen boundaries and reverse direction
  if (_ball.isOutOfBoundsX(0, _display.width())) {
    _ball.reverseXSpeed();
  }

  if (_ball.isOutOfBoundsY(0, _display.height())) {
    _ball.reverseYSpeed();
  }

  // Make sure ball stays within screen bounds
  _ball.forceInside(0, 0, _display.width(), _display.height());

  _ball.draw(_display);

  // Render buffer to screen
  _display.display();

  if (DELAY_LOOP_MS > 0) {
    delay(DELAY_LOOP_MS);
  }
}

/**
 * Call this from setup() to initialize the OLED screen
 */
void initializeOledAndShowStartupScreen() {
  // SSD1306_SWITCHCAPVCC = generate display voltage from 3.3V internally
  if (!_display.begin(SSD1306_SWITCHCAPVCC, 0x3D)) { // Address 0x3D for 128x64
    Serial.println(F("SSD1306 allocation failed"));
    for (;;); // Don't proceed, loop forever
  }

  // Clear the buffer
  _display.clearDisplay();

  _display.setTextSize(1);
  _display.setTextColor(WHITE, BLACK);
  _display.setCursor(0, 0);
  _display.println("Screen initialized!");
  _display.display();
  delay(500);
  _display.clearDisplay();
}

/**
 * Call this every frame to calculate frame rate
 */
void calcFrameRate() {
  unsigned long elapsedTime = millis() - _fpsStartTimeStamp;
  _frameCount++;
  if (elapsedTime > 1000) {
    _fps = _frameCount / (elapsedTime / 1000.0);
    _fpsStartTimeStamp = millis();
    _frameCount = 0;
  }
}

/**
 * Draws the status bar at top of screen with fps
 */
void drawStatusBar() {

  // Draw frame count
  int16_t x1, y1;
  uint16_t w, h;
  _display.getTextBounds("XX.XX fps", 0, 0, &x1, &y1, &w, &h);
  _display.setCursor(_display.width() - w, 0);
  _display.print(_fps);
  _display.print(" fps");
}
