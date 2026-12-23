# SolarTracker

Arduino-based two-axis solar tracker: four light-dependent resistors (LDRs)
compare light on the left/right and top/bottom axes, and two servo motors
pan and tilt a panel toward the brighter side until the difference is
within a small tolerance.

## Hardware requirements

1. 1 x Arduino Uno
2. 2 x Servo Motors
3. 4 x Light Dependent Resistors (LDRs), with pull-down resistors as usual

## Connections

LDRs connect to analog inputs A0-A3; servos connect to digital pins 9 and 10.

| Firmware constant  | Arduino pin | Typical position |
|--------------------|-------------|------------------|
| `kTopLeftLDR`      | A3 (pin 3)  | top left         |
| `kTopRightLDR`     | A1 (pin 1)  | top right        |
| `kDownLeftLDR`     | A2 (pin 2)  | bottom left      |
| `kDownRightLDR`    | A0 (pin 0)  | bottom right     |
| `Horizontal` servo | 9           | pan              |
| `Vertical` servo   | 10          | tilt             |

If your mount is wired differently, adjust the constants at the top of
`SolarTracker.ino`.

## Tuning

Settings live at the top of `SolarTracker.ino`:

- `kDebug`: when `true`, prints averages, differences and servo angles over
  serial at 9600 baud every `kDebugIntervalMs` (250 ms by default).
- `kLoopDelayMs`: delay between sensor reads (default 10 ms).
- `kTolerance`: light difference deadband; smaller values track more eagerly
  and may jitter (default 50 of 0-1023).
- `kServoStep`: degrees moved per loop iteration (default 1).
- Movement limits for both servos (horizontal 65-180, vertical 15-80) and
  initial angles (horizontal 180, vertical 45).

## Development

The Arduino IDE/toolchain is not required to run the host-side simulation
tests. They compile `SolarTracker.ino` against minimal `Arduino.h`/`Servo.h`
stubs and simulate light readings with `g++` or `clang++`:

```bash
bash tests/run_tests.sh
```

The tests cover initial servo positions, deadband behavior, both axes,
simultaneous movement, and limit clamping.

## License

MIT — see [LICENSE](LICENSE).
