// Minimal host-side Arduino stubs used only by tests/run_tests.sh.
#pragma once

#include <cstdint>

const int A0 = 14;
const int A1 = 15;
const int A2 = 16;
const int A3 = 17;

int analogRead(int pin);
void delay(unsigned long ms);
unsigned long millis();

class SerialClass {
public:
  void begin(unsigned long baud);
  void print(const char *text);
  void print(int value);
  void println(int value);
  void println(const char *text);
};

extern SerialClass Serial;
