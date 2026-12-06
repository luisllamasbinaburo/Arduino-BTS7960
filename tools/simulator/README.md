# BTS7960 signal simulator

This host program compiles [the actual controller](../../src/BTS7960.cpp) with the
same GPIO recorder as the [regression tests](../../extras/test/README.md).
It runs a six-phase sequence: coast, left at duty 128, brake, right at duty 192,
brake, coast. Each phase lasts one simulated second; no real delays are used.

## Build and generate

Use CMake 3.16 or later and a C++11 compiler. From the repository root:

```sh
cmake -S tools/simulator -B build/simulator
cmake --build build/simulator --config Release
```

Linux / macOS:

```sh
./build/simulator/bts7960_simulator docs/images
```

Windows with Visual Studio:

```powershell
.\build\simulator\Release\bts7960_simulator.exe docs/images
```

The destination directory must exist. Without an argument it uses `docs/images`.
Outputs:

| File | Contents |
| --- | --- |
| [signals.svg](../../docs/images/signals.svg) | Animated cursor over enable and PWM duty traces |
| [signals.csv](../../docs/images/signals.csv) | Timestamped `pinMode`, `digitalWrite`, `analogWrite` and delay calls |

The SVG plots the commanded duty envelope, not individual PWM pulses or motor
speed. The CSV retains the 100 us interval inside each direction command.
The cursor takes 12 seconds to replay the approximately 6-second trace for readability.
Reduced-motion browser preferences disable the cursor animation.

The banner and wiring diagram are hand-authored SVGs. Only `signals.svg` and
`signals.csv` are generated; CI checks that regeneration leaves them unchanged.
