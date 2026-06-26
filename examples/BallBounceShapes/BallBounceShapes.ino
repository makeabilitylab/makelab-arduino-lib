/**
 * A bouncing ball that collides with one of each shape type: Rectangle,
 * RoundRect, Triangle, and Circle — all randomly placed without overlap
 * on the OLED display.
 *
 * Demonstrates:
 *  - All shape types in the library
 *  - Polymorphism: mixed shape types stored as Shape* pointers
 *  - Collision detection with overlaps()
 *  - Directional bounce using minimum penetration depth
 *  - Velocity with setSpeed(), update(), isOutOfBoundsX/Y()
 *
 * Requires:
 *  - Makeability Lab library (Shape.hpp)
 *  - Adafruit SSD1306 and GFX libraries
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

// The bouncing ball
const int BALL_RADIUS = 3;
Ball _ball(SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2, BALL_RADIUS);

// One of each shape type: Rectangle, RoundRect, Triangle, Circle
const int NUM_OBSTACLES = 4;
Shape* _obstacles[NUM_OBSTACLES];

// Track which obstacles the ball is currently overlapping to avoid
// repeated bounces while the ball is inside a shape (which causes
// the ball to get "stuck" oscillating back and forth)
bool _wasOverlapping[NUM_OBSTACLES];

// for tracking fps
float _fps = 0;
unsigned long _frameCount = 0;
unsigned long _fpsStartTimeStamp = 0;

const bool _drawStatusBar = true;

// Forward declarations
void createObstacles();
bool overlapsAny(const Shape& shape, int count);
void bounceOffShape(const Shape& obstacle);

void setup() {
  Serial.begin(9600);

  // if analog input pin 5 is unconnected, random analog
  // noise will cause the call to randomSeed() to generate
  // different seed numbers each time the sketch runs.
  randomSeed(analogRead(A5));

  initializeOledAndShowStartupScreen();

  // Initialize the ball
  _ball.setDrawFill(true);
  int xSpeed = random(1, 3);
  int ySpeed = random(1, 3);
  if (random(0, 2) == 0) xSpeed = -xSpeed;
  if (random(0, 2) == 0) ySpeed = -ySpeed;
  _ball.setSpeed(xSpeed, ySpeed);

  // Create one of each obstacle shape, ensuring no overlaps
  createObstacles();

  // Initialize overlap tracking — ball starts not touching anything
  for (int i = 0; i < NUM_OBSTACLES; i++) {
    _wasOverlapping[i] = false;
  }

  _fpsStartTimeStamp = millis();
}

/**
 * Creates one of each shape type (Rectangle, RoundRect, Triangle, Circle),
 * randomly positioned so that no shapes overlap each other or the ball's
 * starting position.
 */
void createObstacles() {
  const int MAX_PLACEMENT_ATTEMPTS = 50;

  for (int i = 0; i < NUM_OBSTACLES; i++) {
    bool placed = false;

    for (int attempt = 0; attempt < MAX_PLACEMENT_ATTEMPTS && !placed; attempt++) {
      Shape* candidate = nullptr;

      switch (i) {
        case 0: // Rectangle
        {
          int w = random(12, 24);
          int h = random(10, 20);
          int x = random(2, SCREEN_WIDTH - w - 2);
          int y = random(2, SCREEN_HEIGHT - h - 2);
          candidate = new Rectangle(x, y, w, h);
          break;
        }

        case 1: // RoundRect
        {
          int w = random(14, 26);
          int h = random(10, 18);
          int x = random(2, SCREEN_WIDTH - w - 2);
          int y = random(2, SCREEN_HEIGHT - h - 2);
          int cr = min(3, min(w, h) / 2);
          candidate = new RoundRect(x, y, w, h, cr);
          break;
        }

        case 2: // Triangle — make it large enough to be visible
        {
          // Create an upward-pointing triangle with a noticeable size
          int triWidth = random(16, 28);
          int triHeight = random(14, 24);

          // Pick a random center point, ensuring the triangle fits on screen
          int cx = random(triWidth / 2 + 2, SCREEN_WIDTH - triWidth / 2 - 2);
          int cy = random(triHeight / 2 + 2, SCREEN_HEIGHT - triHeight / 2 - 2);

          int halfW = triWidth / 2;
          int halfH = triHeight / 2;

          candidate = new Triangle(
            cx,          cy - halfH,   // top vertex
            cx - halfW,  cy + halfH,   // bottom-left vertex
            cx + halfW,  cy + halfH    // bottom-right vertex
          );
          break;
        }

        case 3: // Circle
        {
          int radius = random(5, 10);
          int cx = random(radius + 2, SCREEN_WIDTH - radius - 2);
          int cy = random(radius + 2, SCREEN_HEIGHT - radius - 2);
          candidate = new Circle(cx, cy, radius);
          break;
        }
      }

      // Check that candidate doesn't overlap the ball or any
      // previously placed obstacle
      bool hasOverlap = candidate->overlaps(_ball);

      for (int j = 0; j < i && !hasOverlap; j++) {
        if (candidate->overlaps(*_obstacles[j])) {
          hasOverlap = true;
        }
      }

      if (!hasOverlap) {
        _obstacles[i] = candidate;
        placed = true;
      } else {
        delete candidate;
      }
    }

    // If we couldn't place it after MAX_PLACEMENT_ATTEMPTS, just place it
    // at a fixed fallback position (shouldn't happen with 4 shapes on 128x64)
    if (!placed) {
      int fallbackX = 10 + i * 28;
      int fallbackY = 10;
      _obstacles[i] = new Rectangle(fallbackX, fallbackY, 12, 12);
    }
  }
}

void loop() {

  _display.clearDisplay();

  if (_drawStatusBar) {
    drawStatusBar();
  }

  calcFrameRate();

  // Update ball position based on speed
  _ball.update();

  // Bounce off screen edges
  if (_ball.isOutOfBoundsX(0, _display.width())) {
    _ball.reverseXSpeed();
  }
  if (_ball.isOutOfBoundsY(0, _display.height())) {
    _ball.reverseYSpeed();
  }
  _ball.forceInside(0, 0, _display.width(), _display.height());

  // Check for collisions with each obstacle
  for (int i = 0; i < NUM_OBSTACLES; i++) {
    Shape* obstacle = _obstacles[i];
    bool isOverlapping = _ball.overlaps(*obstacle);

    if (isOverlapping && !_wasOverlapping[i]) {
      // Ball just entered this shape — bounce!
      bounceOffShape(*obstacle);
      obstacle->setDrawFill(true);
    } else if (!isOverlapping) {
      obstacle->setDrawFill(false);
    }
    // If isOverlapping && _wasOverlapping[i], do nothing — ball is still
    // inside from a previous frame, don't bounce again or it will get stuck

    _wasOverlapping[i] = isOverlapping;

    obstacle->draw(_display);
  }

  _ball.draw(_display);

  // Render buffer to screen
  _display.display();

  if (DELAY_LOOP_MS > 0) {
    delay(DELAY_LOOP_MS);
  }
}

/**
 * Bounces the ball off an obstacle by determining which side was hit
 * and reversing the appropriate speed component.
 *
 * Uses "minimum penetration depth": calculate how far the ball has
 * penetrated on each axis. The axis with the smaller penetration is
 * the side the ball entered from (it hasn't traveled far on that axis
 * yet), so we reverse speed on that axis and push the ball back out.
 */
void bounceOffShape(const Shape& obstacle) {
  // Calculate overlap depth from each side
  int overlapLeft   = _ball.getRight()  - obstacle.getLeft();
  int overlapRight  = obstacle.getRight() - _ball.getLeft();
  int overlapTop    = _ball.getBottom() - obstacle.getTop();
  int overlapBottom = obstacle.getBottom() - _ball.getTop();

  // Find the minimum overlap on each axis — this is the side the ball
  // is closest to (and therefore most likely entered from)
  int minOverlapX = min(overlapLeft, overlapRight);
  int minOverlapY = min(overlapTop, overlapBottom);

  if (minOverlapX < minOverlapY) {
    // Ball entered from left or right side
    if (overlapLeft < overlapRight) {
      // Ball hit the left side — only reverse if moving rightward
      if (_ball.getXSpeed() > 0) _ball.reverseXSpeed();
      _ball.setX(obstacle.getLeft() - _ball.getWidth() - 1);
    } else {
      // Ball hit the right side — only reverse if moving leftward
      if (_ball.getXSpeed() < 0) _ball.reverseXSpeed();
      _ball.setX(obstacle.getRight() + 1);
    }
  } else {
    // Ball entered from top or bottom
    if (overlapTop < overlapBottom) {
      // Ball hit the top — only reverse if moving downward
      if (_ball.getYSpeed() > 0) _ball.reverseYSpeed();
      _ball.setY(obstacle.getTop() - _ball.getHeight() - 1);
    } else {
      // Ball hit the bottom — only reverse if moving upward
      if (_ball.getYSpeed() < 0) _ball.reverseYSpeed();
      _ball.setY(obstacle.getBottom() + 1);
    }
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

  _display.clearDisplay();
  _display.setTextSize(1);
  _display.setTextColor(WHITE, BLACK);
  _display.setCursor(0, 0);
  _display.println("BallBounceShapes");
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
  int16_t x1, y1;
  uint16_t w, h;
  _display.getTextBounds("XX.XX fps", 0, 0, &x1, &y1, &w, &h);
  _display.setCursor(_display.width() - w, 0);
  _display.print(_fps);
  _display.print(" fps");
}
