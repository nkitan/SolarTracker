// SolarTracker: two-axis solar tracker for Arduino Uno.
// Coded by Ankit Das @ github.com/nkitan
// https://github.com/nkitan/SolarTracker
//
// Four LDRs compare light on the left/right and top/bottom axes; two servos
// pan and tilt a panel toward the brighter side until the difference is
// within the configured tolerance.

#include <Servo.h>

// ---------------------------------------------------------------------------
// Settings (edit these for your setup)
// ---------------------------------------------------------------------------
const bool kDebug = false;           // Print sensor/servo values over serial
const unsigned long kLoopDelayMs = 10;
const int kTolerance = 50;           // Ignore light differences within +/- this
const int kServoStep = 1;            // Degrees moved per loop iteration
const unsigned long kDebugIntervalMs = 250;

// ---------------------------------------------------------------------------
// Hardware connections (Arduino Uno analog pins A0-A3, digital pins 9-10)
// ---------------------------------------------------------------------------
const int kTopLeftLDR = A3;
const int kTopRightLDR = A1;
const int kDownLeftLDR = A2;
const int kDownRightLDR = A0;

const int kHorizontalServoPin = 9;
const int kVerticalServoPin = 10;

// Initial positions, clamped to the movement limits below.
const int kInitialHorizontal = 180;
const int kInitialVertical = 45;

// Servo movement limits (degrees).
const int kHorizontalLimitLow = 65;
const int kHorizontalLimitHigh = 180;
const int kVerticalLimitLow = 15;
const int kVerticalLimitHigh = 80;

Servo Horizontal;
Servo Vertical;

int ServoHorizontal = kInitialHorizontal;
int ServoVertical = kInitialVertical;

unsigned long lastDebugMs = 0;

static int clamp(int value, int low, int high) {
  if (value < low) return low;
  if (value > high) return high;
  return value;
}

// Move a servo one step toward the brighter side, stopping at its limits.
// Only writes to the servo when the angle actually changes.
static void adjustServo(Servo &servo, int &angle, int delta, int low, int high) {
  int next = clamp(angle + delta, low, high);
  if (next == angle) return;
  angle = next;
  servo.write(angle);
}

void setup() {
  if (kDebug) {
    Serial.begin(9600);
  }

  ServoHorizontal = clamp(kInitialHorizontal, kHorizontalLimitLow, kHorizontalLimitHigh);
  ServoVertical = clamp(kInitialVertical, kVerticalLimitLow, kVerticalLimitHigh);

  Horizontal.attach(kHorizontalServoPin);
  Vertical.attach(kVerticalServoPin);
  Horizontal.write(ServoHorizontal);
  Vertical.write(ServoVertical);
  delay(3000);
}

void loop() {
  int topLeft = analogRead(kTopLeftLDR);
  int topRight = analogRead(kTopRightLDR);
  int downLeft = analogRead(kDownLeftLDR);
  int downRight = analogRead(kDownRightLDR);

  int topAverage = (topLeft + topRight) / 2;
  int downAverage = (downLeft + downRight) / 2;
  int leftAverage = (topLeft + downLeft) / 2;
  int rightAverage = (topRight + downRight) / 2;

  int verticalDifference = topAverage - downAverage;
  int horizontalDifference = leftAverage - rightAverage;

  if (kDebug && (millis() - lastDebugMs >= kDebugIntervalMs)) {
    lastDebugMs = millis();
    Serial.print("TOP=");
    Serial.print(topAverage);
    Serial.print(" DOWN=");
    Serial.print(downAverage);
    Serial.print(" LEFT=");
    Serial.print(leftAverage);
    Serial.print(" RIGHT=");
    Serial.print(rightAverage);
    Serial.print(" VDIFF=");
    Serial.print(verticalDifference);
    Serial.print(" HDIFF=");
    Serial.print(horizontalDifference);
    Serial.print(" H=");
    Serial.print(ServoHorizontal);
    Serial.print(" V=");
    Serial.println(ServoVertical);
  }

  if (verticalDifference > kTolerance) {
    adjustServo(Vertical, ServoVertical, kServoStep,
                kVerticalLimitLow, kVerticalLimitHigh);
  } else if (verticalDifference < -kTolerance) {
    adjustServo(Vertical, ServoVertical, -kServoStep,
                kVerticalLimitLow, kVerticalLimitHigh);
  }

  if (horizontalDifference > kTolerance) {
    adjustServo(Horizontal, ServoHorizontal, -kServoStep,
                kHorizontalLimitLow, kHorizontalLimitHigh);
  } else if (horizontalDifference < -kTolerance) {
    adjustServo(Horizontal, ServoHorizontal, kServoStep,
                kHorizontalLimitLow, kHorizontalLimitHigh);
  }

  delay(kLoopDelayMs);
}
