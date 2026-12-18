
#include <Mouse.h>

// Specify pins
const int fdsPin = A0;    // Click
const int leftPin = A1;   // FCU - Left
const int rightPin = A2;  // ECU - Right
const int upPin = A3;     // Biceps - Up
const int downPin = A4;   // Triceps - Down

// Switch
const int enablePin = 2;

// Thresholds (minimum activation readings)
int fdsThreshold = 60;
int leftThreshold = 40;
int rightThreshold = 40;
int upThreshold = 42;
int downThreshold = 35;

// Maximum readings for each muscle
// Provisional values based on the latest test data.
// Recalibrate using comfortable contractions before the demo.
int leftMax = 300;
int rightMax = 150;
int upMax = 240;
int downMax = 215;

// Minimum and maximum cursor speeds
const int minSpeed = 10;
const int maxSpeed = 20;

// Required difference between up and down strengths
const int verticalMargin = 15;

// Click control
bool previousFdsState = false;
bool readyForClick = true;

// Calculate contraction percentage
int calculatePercentage(int value, int minimum, int maximum) {
  if (maximum <= minimum) return 0;

  int percentage = map(value, minimum, maximum, 0, 100);
  return constrain(percentage, 0, 100);
}

// Calculate cursor speed based on contraction percentage
int calculateSpeed(int percentage) {
  return map(percentage, 0, 100, minSpeed, maxSpeed);
}

void setup() {
  Serial.begin(9600);
  pinMode(enablePin, INPUT_PULLUP);
  Mouse.begin();
}

void loop() {
  // Read muscle signals
  int fdsValue = analogRead(fdsPin);
  int leftValue = analogRead(leftPin);
  int rightValue = analogRead(rightPin);
  int upValue = analogRead(upPin);
  int downValue = analogRead(downPin);

  // Display readings
  Serial.print("FDS: ");
  Serial.print(fdsValue);
  Serial.print(" , FCU: ");
  Serial.print(leftValue);
  Serial.print(" , ECU: ");
  Serial.print(rightValue);
  Serial.print(" , Biceps: ");
  Serial.print(upValue);
  Serial.print(" , Triceps: ");
  Serial.println(downValue);

  // Check enable switch
  bool mouseEnabled = (digitalRead(enablePin) == LOW);

  if (mouseEnabled) {

    // Calculate contraction percentages
    int leftStrength = calculatePercentage(leftValue, leftThreshold, leftMax);
    int rightStrength = calculatePercentage(rightValue, rightThreshold, rightMax);
    int upStrength = calculatePercentage(upValue, upThreshold, upMax);
    int downStrength = calculatePercentage(downValue, downThreshold, downMax);

    // Calculate movement speeds
    int leftSpeed = calculateSpeed(leftStrength);
    int rightSpeed = calculateSpeed(rightStrength);
    int upSpeed = calculateSpeed(upStrength);
    int downSpeed = calculateSpeed(downStrength);

    // Check which directions are active
    bool leftActive = leftValue > leftThreshold;
    bool rightActive = rightValue > rightThreshold + 10;
    bool upActive = upValue > upThreshold;
    bool downActive = downValue > downThreshold;

    // Cancel weaker opposing directions on the horizontal axis
    if (leftActive && rightActive) {
      if (leftStrength > rightStrength) {
        rightActive = false;
      }
      else if (rightStrength > leftStrength) {
        leftActive = false;
      }
      else {
        leftActive = false;
        rightActive = false;
      }
    }

    // Cancel weaker opposing directions on the vertical axis
    // The winning direction must be at least 15 percentage points stronger.
    if (upActive && downActive) {
      if (upStrength >= downStrength + verticalMargin) {
        downActive = false;
      }
      else if (downStrength >= upStrength + verticalMargin) {
        upActive = false;
      }
      else {
        // Signals are too similar: do not move vertically
        upActive = false;
        downActive = false;
      }
    }

    // Calculate strongest remaining horizontal and vertical signals
    int horizontalStrength = max(
      leftActive ? leftStrength : 0,
      rightActive ? rightStrength : 0
    );

    int verticalStrength = max(
      upActive ? upStrength : 0,
      downActive ? downStrength : 0
    );

    // Cancel the weaker axis so horizontal and vertical
    // movement cannot happen at the same time
    if (horizontalStrength > 0 && verticalStrength > 0) {
      if (horizontalStrength > verticalStrength) {
        upActive = false;
        downActive = false;
      }
      else if (verticalStrength > horizontalStrength) {
        leftActive = false;
        rightActive = false;
      }
      else {
        leftActive = false;
        rightActive = false;
        upActive = false;
        downActive = false;
      }
    }

    // Move left
    if (leftActive) {
      Mouse.move(-leftSpeed, 0, 0);
    }

    // Move right
    if (rightActive) {
      Mouse.move(rightSpeed, 0, 0);
    }

    // Move up
    if (upActive) {
      Mouse.move(0, -upSpeed, 0);
    }

    // Move down
    if (downActive) {
      Mouse.move(0, downSpeed, 0);
    }

    // Click once when FDS is activated
    bool fdsActive = (fdsValue > fdsThreshold);

    if (fdsActive && !previousFdsState && readyForClick) {
      Mouse.click(MOUSE_LEFT);
      readyForClick = false;
    }

    // Allow another click after relaxing
    if (!fdsActive) {
      readyForClick = true;
    }

    previousFdsState = fdsActive;

  } else {
    previousFdsState = false;
    readyForClick = true;
  }

  delay(20);
}
