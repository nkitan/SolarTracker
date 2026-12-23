// Minimal host-side Servo stub used only by tests/run_tests.sh.
#pragma once

class Servo {
public:
  int attachedPin = -1;
  int angle = -1;

  void attach(int pin) { attachedPin = pin; }
  void write(int degrees) { angle = degrees; }
};
