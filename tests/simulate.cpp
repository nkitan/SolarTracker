// Host-side simulation tests for SolarTracker.ino.
// Compiled and run by tests/run_tests.sh with minimal Arduino stubs.

#include <Arduino.h>
#include <Servo.h>

#include <cstdio>
#include <cstdlib>

static int readings[32];
static unsigned long currentMillis = 0;
static int failures = 0;

extern Servo Horizontal;
extern Servo Vertical;
extern void setup();
extern void loop();

int analogRead(int pin) { return readings[pin]; }
void delay(unsigned long ms) { currentMillis += ms; }
unsigned long millis() { return currentMillis; }

void SerialClass::begin(unsigned long) {}
void SerialClass::print(const char *) {}
void SerialClass::print(int) {}
void SerialClass::println(int) {}
void SerialClass::println(const char *) {}
SerialClass Serial;

// Pin constants match tests/arduino_stubs/Arduino.h.
static const int PIN_TOP_LEFT = A3;
static const int PIN_TOP_RIGHT = A1;
static const int PIN_DOWN_LEFT = A2;
static const int PIN_DOWN_RIGHT = A0;

static void setAllLdr(int value) {
  readings[PIN_TOP_LEFT] = value;
  readings[PIN_TOP_RIGHT] = value;
  readings[PIN_DOWN_LEFT] = value;
  readings[PIN_DOWN_RIGHT] = value;
}

static void expect(const char *name, int actual, int expected) {
  if (actual != expected) {
    std::fprintf(stderr, "FAIL: %s: expected %d, got %d\n", name, expected, actual);
    failures++;
  }
}

static void expectTrue(const char *name, bool condition) {
  if (!condition) {
    std::fprintf(stderr, "FAIL: %s\n", name);
    failures++;
  }
}

int main() {
  setAllLdr(500);
  setup();

  expect("horizontal attached to pin 9", Horizontal.attachedPin, 9);
  expect("vertical attached to pin 10", Vertical.attachedPin, 10);
  expect("initial horizontal angle", Horizontal.angle, 180);
  expect("initial vertical angle", Vertical.angle, 45);

  // Balanced light: no movement.
  setAllLdr(500);
  for (int i = 0; i < 20; i++) loop();
  expect("balanced horizontal stays", Horizontal.angle, 180);
  expect("balanced vertical stays", Vertical.angle, 45);

  // Top brighter: vertical moves up; horizontal stays balanced.
  setAllLdr(500);
  readings[PIN_TOP_LEFT] = 800;
  readings[PIN_TOP_RIGHT] = 800;
  loop();
  expect("top brighter increments vertical", Vertical.angle, 46);
  expect("top brighter leaves horizontal", Horizontal.angle, 180);

  // Within tolerance: no movement (difference of 50 equals threshold).
  setAllLdr(500);
  readings[PIN_TOP_LEFT] = 550;
  readings[PIN_TOP_RIGHT] = 550;
  loop();
  expect("tolerance deadband vertical", Vertical.angle, 46);

  // Left brighter: horizontal moves down; this previously never wrote.
  setAllLdr(500);
  readings[PIN_TOP_LEFT] = 800;
  readings[PIN_DOWN_LEFT] = 800;
  loop();
  expect("left brighter decrements horizontal", Horizontal.angle, 179);

  // Right brighter: horizontal moves back up.
  setAllLdr(500);
  readings[PIN_TOP_RIGHT] = 800;
  readings[PIN_DOWN_RIGHT] = 800;
  loop();
  expect("right brighter increments horizontal", Horizontal.angle, 180);

  // Both axes at once: top-left bright => vertical up, horizontal down.
  setAllLdr(400);
  readings[PIN_TOP_LEFT] = 900;
  int beforeH = Horizontal.angle;
  int beforeV = Vertical.angle;
  loop();
  expect("diagonal horizontal", Horizontal.angle, beforeH - 1);
  expect("diagonal vertical", Vertical.angle, beforeV + 1);

  // Limits clamp and never leave the safe range.
  setAllLdr(0);
  readings[PIN_TOP_LEFT] = 1023;
  readings[PIN_TOP_RIGHT] = 1023;
  for (int i = 0; i < 200; i++) loop();
  expect("vertical upper limit", Vertical.angle, 80);

  setAllLdr(0);
  readings[PIN_DOWN_LEFT] = 1023;
  readings[PIN_DOWN_RIGHT] = 1023;
  for (int i = 0; i < 200; i++) loop();
  expect("vertical lower limit", Vertical.angle, 15);

  setAllLdr(0);
  readings[PIN_TOP_LEFT] = 1023;
  readings[PIN_DOWN_LEFT] = 1023;
  for (int i = 0; i < 200; i++) loop();
  expect("horizontal lower limit", Horizontal.angle, 65);

  setAllLdr(0);
  readings[PIN_TOP_RIGHT] = 1023;
  readings[PIN_DOWN_RIGHT] = 1023;
  for (int i = 0; i < 300; i++) loop();
  expect("horizontal upper limit", Horizontal.angle, 180);

  expectTrue("servos always stay within limits",
             Horizontal.angle >= 65 && Horizontal.angle <= 180 &&
             Vertical.angle >= 15 && Vertical.angle <= 80);

  if (failures == 0) {
    std::puts("All SolarTracker simulation tests passed.");
    return 0;
  }
  std::fprintf(stderr, "%d SolarTracker test(s) failed.\n", failures);
  return 1;
}
