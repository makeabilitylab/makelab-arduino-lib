# Hardware Test Plan — v0.3.0

A hands-on checklist for validating the library on real hardware after the
0.3.0 changes (new `SimpleLineGraph`, the `enum class` migration, new examples,
and cleanup). All examples are confirmed to **compile** on `arduino:avr:uno`;
this plan verifies **runtime behavior**.

## Gear

- Arduino Uno (or compatible)
- SSD1306 128×64 I²C OLED
- Parallax 2-axis joystick
- 3–4 momentary push buttons
- 2 potentiometers
- SD card module + a card with a few files (incl. at least one `.txt`)
- Breadboard + jumper wires
- Serial Monitor / Serial Plotter at **9600 baud**

## Read first — common gotchas

- **OLED address:** every sketch uses **`0x3D`**. If the screen stays black,
  your module is probably **`0x3C`** — edit the
  `_display.begin(SSD1306_SWITCHCAPVCC, 0x3D)` line.
- **OLED wiring (Uno):** SDA→A4, SCL→A5, VCC→3.3V/5V, GND→GND.
- **Joystick orientation:** examples assume `JoystickYDirection::RIGHT`. If an
  axis is swapped or inverted, that constant is the knob to turn.
- The `enum class` change is **invisible at runtime** — the shape/game tests in
  Part B are pure regression and should behave exactly as before.

## Part A — New & changed (priority)

- [ ] **SimpleLineGraphA0** *(new class)* — pot wiper → A0. Expect white
      **vertical bars** marching **left→right**; pot changes bar height live; at
      the right edge the graph **clears and restarts at x=0** (does **not**
      scroll). Check both pot extremes (flat-low, full-height).
- [ ] **ScrollingLineGraphA0** — same A0 pot. Expect a line that **scrolls
      right→left**, auto-scaling Y-axis, and an "A0: ####" label.
- [ ] **ScrollingLineGraphTwoInputs** *(validates `enum class PointSymbol`)* —
      pots on A0 and A1. Expect **two series**, one drawn with **circles** and
      one with **squares**, both scrolling with a shared auto-scale.
- [ ] **ButtonBasic** *(no OLED)* — button pin 2 → GND. Serial prints
      **"Button pressed"** on press and **"Button released"** on release, once
      each, with no bounce/repeat.
- [ ] **SmoothAnalogInput** *(no OLED)* — pot → A0. Serial Plotter shows two
      traces: raw (jumpy) and smoothed (laggy/clean). Flicking the pot makes the
      smoothed trace visibly lag.
- [ ] **ClosestColorMatch** *(no hardware)* — Serial prints
      `Closest color to (240, 20, 30): Red`.
- [ ] **ListSdFiles** *(SD module, CS → pin 10)* — Serial prints the `.txt`
      count and a directory listing. "init failed" → check CS pin/wiring.

## Part B — Regression (confirm the enum migration broke nothing)

- [ ] **BallBounceObjectOriented** — ball bounces off all four edges, stays on
      screen.
- [ ] **BallBounceShapes** *(best test of `enum class ShapeType` at runtime)* —
      ball bounces among a Rectangle/RoundRect/Triangle/Circle; shapes fill
      white on contact.
- [ ] **CollisionTest** — joystick moves the player ball; targets fill when
      overlapped; hold reset to reshuffle.
- [ ] **MoveBallJoystickTest** — joystick moves the ball with correct axis
      directions (flip orientation if not).
- [ ] **Pong** — joystick (left paddle) + buttons on pins 6/7 (right paddle) +
      serve button on pin 5; ball-paddle bounce, scoring, game-over/restart.
- [ ] **FlappyBird** — flap button (pin 4) lifts the bird; pipes scroll;
      collision ends the game; flap to restart.
