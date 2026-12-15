

 // EMG Mouse Group 4

// add mouse library
#include <Mouse.h>

// 'const' prevents the value from changing, 'int' specifies integer value
// 'bicepPin' etc are variable names for each circuit, each relating to a different muscle
// 'Ax' specifies the arduino's input pin for each muscle circuit

const int bicepPin = A0;
const int tricepPin = A1;
const int fcuPin = A2;
const int ecuPin = A3;
const int fdsPin = A4;

// Mouse enable switch connected between pin 2 and GND
const int enablePin = 2;

// Temporary test thresholds - must be calibrated
// Thresholds will be calculated during calibration
int bicepThreshold;
int tricepThreshold;
int fcuThreshold;
int ecuThreshold;
int fdsThreshold;

// Prevent repeated clicks while FDS remains activated
bool previousFdsState = false;
// prevent failed calibration from working mouse
bool calibrationValid = false;




// Function to calibrate one muscle, total starting at 0
int calibrateMuscle(int musclePin) { long relaxedTotal = 0; long contractedTotal = 0;

  // Measure relaxed muscle
  Serial.println("Relax your muscle");

  for (int i = 0; i < 100; i++) {
    relaxedTotal += analogRead(musclePin);
    delay(10);
  }

  int relaxedAverage = relaxedTotal / 100;

  // Ask user to contract muscle
  Serial.println("Now contract your muscle");

  delay(1000);

  // Measure contracted muscle
  for (int i = 0; i < 100; i++) {
    contractedTotal += analogRead(musclePin);
    delay(10);
  }

int contractedAverage = contractedTotal / 100;

// Check whether contracted reading is higher than relaxed reading
if (contractedAverage <= relaxedAverage) {

  Serial.println("Calibration failed!");
  Serial.println("Contracted signal was not higher than relaxed signal.");

  return -1;
}

// Calculate threshold halfway between both averages
int threshold = (relaxedAverage + contractedAverage) / 2;

  Serial.print("Calculated threshold: ");
  Serial.println(threshold);  return threshold;}







void setup() {
  Serial.begin(9600); pinMode(enablePin, INPUT_PULLUP); Serial.println("EMG Mouse Calibration");

  // Calibrate each muscle separately
  bicepThreshold = calibrateMuscle(bicepPin);
  tricepThreshold = calibrateMuscle(tricepPin);
  fcuThreshold = calibrateMuscle(fcuPin);
  ecuThreshold = calibrateMuscle(ecuPin);
  fdsThreshold = calibrateMuscle(fdsPin);

  Serial.println("Calibration complete!");
}

// Check whether all five calibrations were successful
if (
  bicepThreshold >= 0 &&
  tricepThreshold >= 0 &&
  fcuThreshold >= 0 &&
  ecuThreshold >= 0 &&
  fdsThreshold >= 0
) {
  calibrationValid = true;
  Serial.println("Calibration successful!");
}
else {
  calibrationValid = false;
  Serial.println("Calibration unsuccessful. Mouse control disabled.");
}




// loop:

void loop() {

  // Read the signal from each muscle circuit
  int bicepValue = analogRead(bicepPin);
  int tricepValue = analogRead(tricepPin);
  int fcuValue = analogRead(fcuPin);
  int ecuValue = analogRead(ecuPin);
  int fdsValue = analogRead(fdsPin);

  // Check whether the mouse enable switch is ON
  // Switch ON = pin connected to GND
  bool mouseEnabled = (digitalRead(enablePin) == LOW);

  // Print the readings for testing purposes
  Serial.print("Bicep: ");
  Serial.print(bicepValue);

  Serial.print(" | Tricep: ");
  Serial.print(tricepValue);

  Serial.print(" | FCU: ");
  Serial.print(fcuValue);

  Serial.print(" | ECU: ");
  Serial.print(ecuValue);

  Serial.print(" | FDS: ");
  Serial.println(fdsValue);

 if (mouseEnabled && calibrationValid) {

  // Added speed compenent to each:
  //1023 is the maximum ADC reading, this can be changed to maximum measured reading after testing

//map() converts the analogue reading into a movement speed.
//1 is the slowest movement.
//10 is the fastest movement.
// constrain() keeps the speed between 1 and 10.
   
    // Bicep activated = move mouse upward
  if (bicepValue > bicepThreshold) {

  int speed = map(bicepValue, bicepThreshold, 1023, 1, 10);

  speed = constrain(speed, 1, 10);

  Mouse.move(0, -speed, 0);}

    // Tricep activated = move mouse downwards
  if (tricepValue > tricepThreshold) {

  int speed = map(bicepValue, tricepThreshold, 1023, 1, 10);

  speed = constrain(speed, 1, 10);

  Mouse.move(0, speed, 0);
}

    // FCU activated = move mouse left

   if (fcuValue > fcuThreshold) {

  int speed = map(fcuValue, fcuThreshold, 1023, 1, 10);

  speed = constrain(speed, 1, 10);

  Mouse.move(-speed, 0, 0);
}
    // ECU activated = move mouse right

   if (ecuValue > ecuThreshold) {

  int speed = map(ecuValue, ecuThreshold, 1023, 1, 10);

  speed = constrain(speed, 1, 10);

  Mouse.move(speed, 0, 0);
}

    // FDS activated = left click once
    //previousFdsState ensures a held fist does not cause multiple clicks
    if (fdsValue > fdsThreshold && !previousFdsState) {Mouse.click(MOUSE_LEFT);
      previousFdsState = true;  }

    // Reset click detection when FDS is relaxed
    if (fdsValue <= fdsThreshold) {previousFdsState = false;  }

  } else {
    // Reset click detection when mouse is disabled
    previousFdsState = false;}

  // Delay between readings
  delay(10);
}

//Test double click and consider feature that recognises two clenches within a set time window, for example 500 milliseconds
