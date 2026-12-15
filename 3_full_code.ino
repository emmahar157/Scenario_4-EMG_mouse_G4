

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
const int bicepThreshold = 600;
const int tricepThreshold = 600;
const int fcuThreshold = 600;
const int ecuThreshold = 600;
const int fdsThreshold = 600;

// Prevent repeated clicks while FDS remains activated
bool previousFdsState = false;

void setup() {
  Serial.begin(9600);

  pinMode(enablePin, INPUT_PULLUP);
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

  if (mouseEnabled) {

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
