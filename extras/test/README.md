# Host regression tests

The tests compile the real [library source](../../src/BTS7960.cpp) against a small
Arduino GPIO recorder. No board, serial port or third-party test framework is needed.
Use CMake 3.16 or later and a C++11 compiler (GCC, Clang or Visual Studio 2022).

Run these commands from the repository root:

```sh
cmake -S extras/test -B build/test
cmake --build build/test --config Release
ctest --test-dir build/test -C Release --output-on-failure
```

Eight cases cover shared and separate enable wiring, explicit pin 0, all 256 duty
values in both directions, reversal ordering and its 100 us interval, `Stop()`,
retained duty across `Disable()` / `Enable()`, and independent controllers.
Assertions remain active in Release builds.

The recorder observes software calls. It does not emulate timers, electrical
signals, protection circuitry, motor inertia or a specific board's startup behavior.
