
// EMG Mouse Group 4


// First test: Read analogue voltage

const int bicepPin = A0;
//(circuits not complete):
//const int tricepPin = A1;
//const int fcuPin = A2;
//const int ecuPin = A3;
//const int fdsPin = A4; 

// 'const' prevents the value from changing, 'int' specifies integer value
// 'bicepPin' etc are variable names for each circuit, each relating to a different muscle 
// 'Ax' specifies the arduino's input pin for each muscle circuit 

void setup() {
  Serial.begin(9600);
}

void loop() {
  int bicepValue = analogRead(bicepPin);Serial.println(bicepValue);delay(10);}

