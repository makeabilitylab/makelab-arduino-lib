# Changelog

All notable changes to the MakeabilityLab Arduino library are documented here.
This project adheres to [Semantic Versioning](https://semver.org/).

## [0.3.0]

### Added
- **`SimpleLineGraph`** — the simplest, non-scrolling line graph: it fills the
  screen left to right, then clears and restarts at x=0. Keeps no history
  buffer (the OLED framebuffer is the "memory").
- New example sketches for previously uncovered classes: `SimpleLineGraphA0`,
  `ScrollingLineGraphA0`, `ScrollingLineGraphTwoInputs`, `ButtonBasic`,
  `SmoothAnalogInput`, `ClosestColorMatch`, and `ListSdFiles`.
- `Button`: `wasReleased()` and `wasJustPressed()` edge detectors — clearer
  companions to the legacy `wasPressed()` (which, despite its name, fires on
  release and is now documented as such). Added `timeSinceLastRead()` and
  `lastReadTimestamp()`.

### Changed (breaking)
- The four public enums are now **scoped (`enum class`)**: `ShapeType`,
  `PointSymbol`, `JoystickYDirection`, and `GraphPrimitive`. Enumerators must
  now be qualified — e.g. `JoystickYDirection::RIGHT`, `PointSymbol::CIRCLE`.
  This fixes a latent name collision (`CIRCLE`/`TRIANGLE` were defined in both
  `ShapeType` and `PointSymbol`) that broke compilation when `Shape.hpp` and a
  graph header were included together.
- **Removed `LineGraph.hpp` / `MultiValueScrollingLineGraph`** — a superseded,
  unused draft whose API is a strict subset of `ScrollingLineGraphMultiValue`.

### Fixed
- `ScrollingLineGraphMultiValue` now deletes its copy constructor/assignment
  (it owns heap memory), preventing a double-free on copy.
- `MovingAverageFilter` guards against a non-positive window size.
- `ScrollingLineGraph` guards against a non-positive buffer size.
- `Button` no longer emits a `-Wreorder` warning (constructor initializer-list
  order now matches declaration order).

### Internal / housekeeping
- Standardized on `bool` (over Arduino's `boolean`) and `nullptr` (over `NULL`).
- `Shape::distance()` now uses integer multiplication instead of `pow(x, 2)`
  (faster and exact on AVR).
- Removed dead code and commented-out debug prints; filled in doc stubs.
- Example headers updated to the shared author footer.

## [0.2.0]
- Added Library Manager badge; first release published to the Arduino Library
  Manager.

## [0.1.0]
- Initial release, extracted from the makeabilitylab/arduino repository.

[0.3.0]: https://github.com/makeabilitylab/makelab-arduino-lib
[0.2.0]: https://github.com/makeabilitylab/makelab-arduino-lib
[0.1.0]: https://github.com/makeabilitylab/makelab-arduino-lib
