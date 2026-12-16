
 // EMG Mouse Group 4 - Click Only

#include <Mouse.h>

// FDS EMG circuit connected to analogue pin A4
const int fdsPin = A4;

// Mouse enable switch connected between pin 2 and GND
const int enablePin = 2;

// Automatically calculated FDS threshold
int fdsThreshold = -1;

// Check whether calibration succeeded
bool calibrationValid = false;

// Prevent repeated clicks while muscle stays contracted
bool previousFdsState = false;


// Displays a 3-second countdown
void countdown() {
  for (int i = 3; i > 0; i--) {
    Serial.println(i);
    delay(1000);
  }
  Serial.println("START!");
}


// Function to calibrate the FDS muscle
int calibrateFDS() {

  long relaxedTotal = 0;
  long contractedTotal = 0;

  // 1. Measure relaxed muscle
  Serial.println("Relax your finger flexor. Get ready...");
  countdown();

  for (int i = 0; i < 100; i++) {
    relaxedTotal += analogRead(fdsPin);
    delay(10);
  }

  int relaxedAverage = relaxedTotal / 100;

  Serial.print("Relaxed average: ");
  Serial.println(relaxedAverage);


  // 2. Measure contracted muscle
  Serial.println("Prepare to contract your finger flexor...");
  countdown();

  Serial.println("Contract your finger flexor and hold!");

  for (int i = 0; i < 100; i++) {
    contractedTotal += analogRead(fdsPin);
    delay(10);
  }

  int contractedAverage = contractedTotal / 100;

  Serial.print("Contracted average: ");
  Serial.println(contractedAverage);


  // Check whether contracted reading is higher
  if (contractedAverage <= relaxedAverage) {
    Serial.println("Calibration failed!");
    return -1;
  }

  // Calculate threshold halfway between averages
  int threshold = (relaxedAverage + contractedAverage) / 2;

  Serial.print("Calculated FDS threshold: ");
  Serial.println(threshold);

  return threshold;
}


void setup() {

  Serial.begin(9600);

  pinMode(enablePin, INPUT_PULLUP);

  Serial.println("FDS CLICK CALIBRATION");

  // Automatically calibrate FDS
  fdsThreshold = calibrateFDS();

  // Check calibration
  if (fdsThreshold >= 0) {
    calibrationValid = true;
    Serial.println("Calibration successful!");
  }
  else {
    calibrationValid = false;
    Serial.println("Calibration failed. Mouse control disabled.");
  }
}


void loop() {

  // Read FDS signal
  int fdsValue = analogRead(fdsPin);

  // Check whether mouse enable switch is ON
  // ON = pin connected to GND
  bool mouseEnabled = (digitalRead(enablePin) == LOW);

  // Display live readings
  Serial.print("FDS reading: ");
  Serial.print(fdsValue);

  if (calibrationValid && fdsValue > fdsThreshold) {
    Serial.println(" | FINGER FLEXOR ACTIVATED");
  }
  else {
    Serial.println(" | FINGER FLEXOR RELAXED");
  }

  // Click once when FDS first becomes activated
  if (mouseEnabled && calibrationValid) {

    if (fdsValue > fdsThreshold && !previousFdsState) {

      Mouse.click(MOUSE_LEFT);

      previousFdsState = true;

      Serial.println("LEFT CLICK");
    }

    // Reset when muscle relaxes
    if (fdsValue <= fdsThreshold) {
      previousFdsState = false;
    }

  } else {
    // Reset click detection when mouse is disabled
    previousFdsState = false;
  }

  delay(10);
}

