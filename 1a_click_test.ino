/*
  EMG Mouse - Group 4
  FDS Click Only
*/

#include <Mouse.h>

// FDS EMG circuit connected to Stage 5 output
const int fdsPin = A0;

// Enable switch connected between D2 and Arduino GND
const int enablePin = 2;

int fdsThreshold = -1;
int releaseThreshold = -1;

bool calibrationValid = false;
bool previousFdsState = false;

// Detects whether contraction increases or decreases the signal
bool contractionIncreases = true;

// Relaxation must last 500 ms before another click
const unsigned long relaxationTime = 500;
unsigned long relaxedStartTime = 0;
bool readyForNextClick = true;


// 3-second countdown
void countdown() {
  for (int i = 3; i > 0; i--) {
    Serial.println(i);
    delay(1000);
  }
  Serial.println("START!");
}


// Collect average readings over 500 samples
int collectAverage() {
  long total = 0;

  for (int i = 0; i < 500; i++) {
    total += analogRead(fdsPin);
    delay(10);
  }

  return total / 500;
}


// Calibrate FDS muscle
int calibrateFDS() {

  Serial.println("RELAX YOUR FINGER FLEXOR");
  countdown();

  int relaxedAverage = collectAverage();

  Serial.print("Relaxed average: ");
  Serial.println(relaxedAverage);

  Serial.println("PREPARE TO CONTRACT");
  countdown();

  Serial.println("CONTRACT YOUR FINGER FLEXOR AND HOLD!");

  int contractedAverage = collectAverage();

  Serial.print("Contracted average: ");
  Serial.println(contractedAverage);

  if (contractedAverage == relaxedAverage) {
    Serial.println("Calibration failed: no difference detected.");
    return -1;
  }

  // Identify signal direction
  contractionIncreases = (contractedAverage > relaxedAverage);

  int difference = abs(contractedAverage - relaxedAverage);

  // Activation threshold: 80% towards contraction
  // Release threshold: 40% towards contraction
  if (contractionIncreases) {

    fdsThreshold = relaxedAverage + (difference * 80L) / 100;
    releaseThreshold = relaxedAverage + (difference * 40L) / 100;

  } else {

    fdsThreshold = relaxedAverage - (difference * 80L) / 100;
    releaseThreshold = relaxedAverage - (difference * 40L) / 100;
  }

  Serial.print("Activation threshold: ");
  Serial.println(fdsThreshold);

  Serial.print("Release threshold: ");
  Serial.println(releaseThreshold);

  return fdsThreshold;
}


void setup() {

  Serial.begin(9600);

  pinMode(enablePin, INPUT_PULLUP);

  Serial.println("FDS CLICK CALIBRATION");

  delay(1500);

  // Perform automatic calibration
  fdsThreshold = calibrateFDS();

  if (fdsThreshold >= 0) {

    calibrationValid = true;

    // Initialise USB mouse on Arduino Leonardo
    Mouse.begin();

    Serial.println("Calibration successful!");
    Serial.println("Mouse control ready.");

  } else {

    calibrationValid = false;

    Serial.println("Calibration failed. Mouse disabled.");
  }
}


void loop() {

  int fdsValue = analogRead(fdsPin);

  // Check enable switch
  bool mouseEnabled = (digitalRead(enablePin) == LOW);

  // Determine whether FDS is contracted using hysteresis
  if (!previousFdsState) {

    if (contractionIncreases && fdsValue >= fdsThreshold) {
      previousFdsState = true;
    }

    else if (!contractionIncreases && fdsValue <= fdsThreshold) {
      previousFdsState = true;
    }

  } else {

    if (contractionIncreases && fdsValue <= releaseThreshold) {
      previousFdsState = false;
    }

    else if (!contractionIncreases && fdsValue >= releaseThreshold) {
      previousFdsState = false;
    }
  }

  // Display live readings
  Serial.print("Thresholds: ");
  Serial.print(fdsThreshold)
  Serial.print(releaseThreshold)
  Serial.print("FDS reading: ");
  Serial.print(fdsValue);

  if (previousFdsState && calibrationValid) {
    Serial.println(" | FINGER FLEXOR CONTRACTED");
  } else {
    Serial.println(" | FINGER FLEXOR RELAXED");
  }

  // Only control mouse when enabled and calibrated
  if (mouseEnabled && calibrationValid) {

    // Detect the beginning of a contraction
    if (previousFdsState && readyForNextClick) {

      Mouse.click(MOUSE_LEFT);

      Serial.println("LEFT CLICK");

      readyForNextClick = false;
      relaxedStartTime = 0;

      delay(50);
    }

    // Require continuous relaxation before rearming
    if (!previousFdsState && !readyForNextClick) {

      if (relaxedStartTime == 0) {
        relaxedStartTime = millis();
      }

      if (millis() - relaxedStartTime >= relaxationTime) {

        readyForNextClick = true;

        Serial.println("READY FOR NEXT CLICK");
      }
    }

    // If the muscle contracts again before 500 ms,
    // restart the relaxation timer
    if (previousFdsState) {
      relaxedStartTime = 0;
    }

  } else {

    // Reset relaxation timing when mouse is disabled
    relaxedStartTime = 0;
  }

  delay(80);
}
