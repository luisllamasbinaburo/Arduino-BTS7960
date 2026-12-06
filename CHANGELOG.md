# Changelog

## 1.0.1 - 2026-12-07

### Fixed

- The three-pin constructor no longer configures unrelated pin 0 as an output.
- The four-pin constructor now handles pin 0 as a real enable pin.
- Corrected the documented PWM argument type to `uint8_t` and the syntax map heading.

### Added

- Minimal and separate-enable examples, plus a bidirectional PWM ramp.
- PlatformIO metadata and continuous integration for Uno, ESP8266 and ESP32.
- Host regression tests and a signal simulator that compiles the library source.
- Wiring, signal diagrams and a complete API and hardware guide.

The public constructors and methods are unchanged. Existing three-pin sketches need no edits.
In the four-pin constructor, `R_EN = 0` now means physical pin 0; use the three-pin
constructor for a shared enable connection.

## 1.0.0

- Initial library with shared or separate enable pins, PWM direction control,
  braking and bridge disable.
- Subsequent pre-1.0.1 repository changes corrected `Stop()` to set both PWM pins low.
