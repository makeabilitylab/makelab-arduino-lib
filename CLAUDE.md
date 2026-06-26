# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## What this is

The **MakeabilityLab** Arduino library — shared classes for physical computing
courses (joystick input, OLED shapes/graphics & collision, scrolling graphs,
signal filtering, color matching, SD file utilities). It is a proper, installable
Arduino library, recently extracted from the main `arduino` repo (commit
`11fddc0`, "Moved code from .../arduino").

This work is part of the **v2.0 textbook modernization** (summer 2026): improving
code quality, comments, clarity, and correctness across the lab's teaching code.
This library is teaching material — optimize for a student reading it.

## Cross-repo context (important)

This library does not live alone. A session here should know its neighbors (all
cloned locally; other Claude Code sessions may be active in them):

- **`arduino` repo** (`d:\git\arduino`, github.com/makeabilitylab/arduino) — the
  main consumer. ~30 sketches `#include` these `.hpp` headers. On the dev machine
  the Arduino `libraries/MakeabilityLab` folder is a **directory junction** →
  this repo, so edits here are immediately live for those sketches and their
  compile checks. **Changing a public class/method API here can break sketches
  there** — grep the arduino repo before renaming/removing anything public.
- **`physcomp` textbook** (`d:\git\physcomp`, makeabilitylab.github.io/physcomp) —
  lessons reference these classes; class/header docs link back to specific lesson
  URLs. Renaming/moving a lesson breaks those inbound links (and vice versa).
- **`signals`** (`d:\git\signals`) and **`p5js`** (`d:\git\p5js`) — sibling
  teaching repos that share the **author footer** convention (below).

The **canonical header/footer convention** is defined in the arduino repo at
`docs/sketch-header-template.md`. That doc governs `.ino` *sketch* headers; this
library uses Doxygen-style *file* headers (see Conventions), but the **author
footer is shared** across all repos.

## Structure

- `src/*.hpp` — the library. **Header-only** (classes implemented inline in `.hpp`).
  Classes: `Shape`/`Rectangle`/`RoundRect`/`Triangle`/`Circle`/`Ball` (`Shape.hpp`),
  `Button`, `ParallaxJoystick`, `MovingAverageFilter`, `SimpleLineGraph`
  (non-scrolling), `ScrollingLineGraph`, `ScrollingLineGraphMultiValue`,
  `GraphLine` (building block for the multi-value graph), `ColorName`, `FileUtils`.
  NOTE: `LineGraph.hpp`/`MultiValueScrollingLineGraph` was removed — it was a
  superseded, unused draft of `ScrollingLineGraphMultiValue`.
- `examples/` — games/shapes: `BallBounceObjectOriented`, `BallBounceShapes`,
  `CollisionTest`, `FlappyBird`, `MoveBallJoystickTest`, `Pong`. Graphs:
  `SimpleLineGraphA0`, `ScrollingLineGraphA0`, `ScrollingLineGraphTwoInputs`.
  Standalone classes: `ButtonBasic`, `SmoothAnalogInput`, `ClosestColorMatch`,
  `ListSdFiles`.
- `library.properties` — name `MakeabilityLab`, version `0.3.0`,
  `depends=Adafruit SSD1306, Adafruit GFX Library` (installing the lib pulls these).
- `keywords.txt` — Arduino IDE syntax highlighting; **keep in sync** when adding,
  renaming, or removing public classes/methods.
- `README.md` — has the class table and install instructions (Library Manager or clone/symlink).

## Build / test

There is **no CI yet** (a v2.0 opportunity — see below). `arduino-cli` is installed
on this machine at `C:\Program Files\Arduino CLI\arduino-cli.exe` (may not be on
PATH; call by full path if needed). Compile an example to verify changes:

```bash
arduino-cli compile --fqbn arduino:avr:uno examples/Pong
```

Verified compiling on `arduino:avr:uno`: `examples/Pong`, `examples/FlappyBird`.
Examples that target OLED/joystick hardware still compile on Uno. Installed cores
on this machine: `arduino:avr`, `arduino:renesas_uno`, `esp32:esp32`,
`adafruit:samd`, `adafruit:nrf52`.

**Testing opportunities for v2.0** (discuss before building):
- **Compile the examples in CI** on every PR (the floor — mirrors what the arduino
  repo is setting up). Use the `arduino/compile-sketches` action.
- **Unit-test the pure-logic classes off-device** — `MovingAverageFilter`,
  `Shape` collision math, `ColorName` matching are testable without hardware
  (host build + a framework like AUnit / ArduinoFake, or desktop GoogleTest).
  This is where deeper testing pays off and naturally belongs in *this* repo
  rather than the arduino repo.

## Conventions

- **`.hpp` extension**, header-only, `#pragma once`.
- **Doxygen-style file/class headers**: `/** @file … @brief … @section usage
  @code … @endcode @author … */`. Keep this style for library headers.
- **GOTCHA — never nest `*/` inside a `/** … */` doc block.** Inline block
  comments like `/* held down */` inside an `@code` example prematurely close the
  doc comment, turning the rest into stray code (compile error "stray '@' in
  program"). This exact bug was just fixed in `Button.hpp` — use `//` line
  comments inside `@code` examples.
- **Author footer.** Headers currently end with the older
  `@author Jon E. Froehlich` / `@jonfroehlich` / URL style. The arduino repo's
  *sketch* convention recently moved to:
  ```
  By Professor Jon E. Froehlich
  Director, Makeability Lab: https://makeabilitylab.cs.washington.edu/
  Physical Computing Textbook: https://makeabilitylab.github.io/physcomp/
  ```
  **Open question for this repo:** whether to align the library's `.hpp` headers
  to that footer. Worth deciding deliberately rather than drifting.
- **Public API stability:** before renaming/removing anything public, grep the
  arduino repo (`d:\git\arduino`) for usages — sketches there compile against this
  via the junction.
- Update `keywords.txt` and `library.properties` (`version`, `depends`) alongside
  code changes that affect them.

## Recent context

- `Tone32.hpp` was intentionally **removed** (commit `3d8faae`) — ESP32 now
  supports native `tone()`. A few sketches in the arduino repo still `#include
  <Tone32.hpp>` and are being migrated there.
- Library is pre-1.0 (`0.1.0`); just extracted from the arduino repo.
