
/*
  EMG Mouse - Group 4
  FCU Left / ECU Right
  Variable cursor speed
*/

#include <Mouse.h>

// EMG inputs
const int leftPin = A1;   // FCU
const int rightPin = A2;  // ECU

// Enable switch between D2 and GND
const int enablePin = 2;

// Thresholds
int leftThreshold = -1;
int rightThreshold = -1;

// Calibration averages
int leftRelaxedAverage = 0;
int leftContractedAverage = 0;
int rightRelaxedAverage = 0;
int rightContractedAverage = 0;

// Calibration status
bool calibrationValid = false;

// Signal direction
bool leftContractionIncreases = true;
bool rightContractionIncreases = true;

// Cursor speed limits
const int minSpeed = 1;
const int maxSpeed = 20;


// 3-second countdown
void countdown() {
  for (int i = 3; i > 0; i--) {
    Serial.println(i);
    delay(1000);
  }
  Serial.println("START!");
}


// Collect average readings over 500 samples
int collectAverage(int pin) {
  long total = 0;

  for (int i = 0; i < 500; i++) {
    total += analogRead(pin);
    delay(10);
  }

  return total / 500;
}


// Calibrate one muscle
int calibrateMuscle(int pin, const char* muscleName,
                    bool &contractionIncreases,
                    int &relaxedAverage,
                    int &contractedAverage) {

  Serial.print("RELAX YOUR ");
  Serial.println(muscleName);
  countdown();

  relaxedAverage = collectAverage(pin);

  Serial.print("Relaxed average: ");
  Serial.println(relaxedAverage);

  Serial.print("CONTRACT YOUR ");
  Serial.println(muscleName);
  countdown();

  contractedAverage = collectAverage(pin);

  Serial.print("Contracted average: ");
  Serial.println(contractedAverage);

  if (contractedAverage == relaxedAverage) {
    Serial.println("Calibration failed!");
    return -1;
  }

  contractionIncreases = (contractedAverage > relaxedAverage);

  int difference = abs(contractedAverage - relaxedAverage);

  int threshold;

  if (contractionIncreases) {
    threshold = relaxedAverage + (difference * 60L) / 100;
  } else {
    threshold = relaxedAverage - (difference * 60L) / 100;
  }

  Serial.print("Calculated threshold: ");
  Serial.println(threshold);

  return threshold;
}


// Calculate cursor speed based on contraction strength
int calculateSpeed(int value, int relaxedAverage,
                   int contractedAverage, bool contractionIncreases) {

  int strength;

  if (contractionIncreases) {
    strength = value - relaxedAverage;
  } else {
    strength = relaxedAverage - value;
  }

  int totalRange = abs(contractedAverage - relaxedAverage);

  if (totalRange <= 0) {
    return minSpeed;
  }

  strength = constrain(strength, 0, totalRange);

  int speed = map(strength, 0, totalRange, minSpeed, maxSpeed);

  return constrain(speed, minSpeed, maxSpeed);
}


void setup() {

  Serial.begin(9600);

  pinMode(enablePin, INPUT_PULLUP);

  Serial.println("LEFT / RIGHT MOUSE CALIBRATION");

  delay(1500);

  // Calibrate FCU
  Serial.println("--- LEFT: FCU ---");

  leftThreshold = calibrateMuscle(
    leftPin, "FCU", leftContractionIncreases,
    leftRelaxedAverage, leftContractedAverage
  );

  // Calibrate ECU
  Serial.println("--- RIGHT: ECU ---");

  rightThreshold = calibrateMuscle(
    rightPin, "ECU", rightContractionIncreases,
    rightRelaxedAverage, rightContractedAverage
  );

  // Check both calibrations
  if (leftThreshold >= 0 && rightThreshold >= 0) {

    calibrationValid = true;

    Mouse.begin();

    Serial.println("Calibration successful!");
    Serial.println("Mouse control ready.");

  } else {

    calibrationValid = false;

    Serial.println("Calibration failed. Mouse disabled.");
  }
}


void loop() {

  // Read both muscle signals
  int leftValue = analogRead(leftPin);
  int rightValue = analogRead(rightPin);

  // Check enable switch
  bool mouseEnabled = (digitalRead(enablePin) == LOW);

  // Detect FCU contraction
  bool leftActivated;

  if (leftContractionIncreases) {
    leftActivated = (leftValue > leftThreshold);
  } else {
    leftActivated = (leftValue < leftThreshold);
  }

  // Detect ECU contraction
  bool rightActivated;

  if (rightContractionIncreases) {
    rightActivated = (rightValue > rightThreshold);
  } else {
    rightActivated = (rightValue < rightThreshold);
  }

  // Calculate movement speed
  int leftSpeed = calculateSpeed(
    leftValue, leftRelaxedAverage,
    leftContractedAverage, leftContractionIncreases
  );

  int rightSpeed = calculateSpeed(
    rightValue, rightRelaxedAverage,
    rightContractedAverage, rightContractionIncreases
  );

  // Display readings
  Serial.print("FCU: ");
  Serial.print(leftValue);

  Serial.print(" , ECU: ");
  Serial.print(rightValue);

  Serial.print(" , Left speed: ");
  Serial.print(leftSpeed);

  Serial.print(" , Right speed: ");
  Serial.println(rightSpeed);

  // Control mouse only when enabled and calibrated
  if (mouseEnabled && calibrationValid) {

    // Move cursor left
    if (leftActivated && !rightActivated) {
      Mouse.move(-leftSpeed, 0, 0);
    }

    // Move cursor right
    else if (rightActivated && !leftActivated) {
      Mouse.move(rightSpeed, 0, 0);
    }
  }

  delay(20);
}
