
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




// Temporary test thresholds - must be calibrated
const int bicepThreshold = 600;
const int tricepThreshold = 600;
const int fcuThreshold = 600;
const int ecuThreshold = 600;
const int fdsThreshold = 600;






void setup() {
  Serial.begin(9600);
}




// loop:

void loop() {

  // Read the signal from each muscle circuit
  int bicepValue = analogRead(bicepPin);
  int tricepValue = analogRead(tricepPin);
  int fcuValue = analogRead(fcuPin);
  int ecuValue = analogRead(ecuPin);
  int fdsValue = analogRead(fdsPin);

  // Print the readings for each muscle (for testing purposes, can be removed later)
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



  

  // Check whether each muscle is above its threshold
  if (bicepValue > bicepThreshold) { Serial.println("BICEP ACTIVATED"); }

  if (tricepValue > tricepThreshold) {Serial.println("TRICEP ACTIVATED"); }

  if (fcuValue > fcuThreshold) {Serial.println("FCU ACTIVATED"); }

  if (ecuValue > ecuThreshold) {Serial.println("ECU ACTIVATED");}

  if (fdsValue > fdsThreshold) {Serial.println("FDS ACTIVATED");}

  // Delay (this must be tested to ensure high enough sampling rate. according to nyquist theorem we need at least 9.64 readings per second fs = enveloped frequency x 2)
  delay(100);
}




