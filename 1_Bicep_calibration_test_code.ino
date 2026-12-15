

/*
  EMG Mouse - Group 4
  Bicep signal test
*/

const int bicepPin = A0;

// Temporary threshold - we will calibrate this
int bicepThreshold = 600;

void setup() {
  Serial.begin(9600);
}

void loop() {
  // Read the signal from the bicep circuit
  int bicepValue = analogRead(bicepPin);

  // Print the actual reading
  Serial.print("Bicep reading: ");
  Serial.println(bicepValue);

  // Check whether the reading is above the threshold
  if (bicepValue > bicepThreshold) {
    Serial.println("BICEP ACTIVATED");
  } else {
    Serial.println("Bicep relaxed");
  }

  delay(100);
}

// To calibrate:

// 1. Measure relaxed muscle
// observe for 10 seconds and record readings
// find the typical range

//2. Measure the activated muscle
// contract the bicep (consistantly)
// observe for 10 seconds and record typical range

// 3. choose a threshold based on these values (a number between relaxed and activated ideally)
