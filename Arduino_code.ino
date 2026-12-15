
// EMG Mouse Group 4



// add mouse librarary
#include <Mouse.h>

// 'const' prevents the value from changing, 'int' specifies integer value
// 'bicepPin' etc are variable names for each circuit, each relating to a different muscle 
// 'Ax' specifies the arduino's input pin for each muscle circuit 

const int bicepPin = A0;
//(circuits not complete):
//const int tricepPin = A1;
//const int fcuPin = A2;
//const int ecuPin = A3;
//const int fdsPin = A4; 

// Temporary test threshold - must be calibrated
const int bicepThreshold = 600;

void setup() {
  Serial.begin(9600);
}

void loop() {
  int bicepValue = analogRead(bicepPin);
  Serial.println(bicepValue);
  //If the signal is above the threshold, move the mouse upwards:
    if (bicepValue > bicepThreshold) {  Mouse.move(0, -5, 0); }
  delay(10);}




