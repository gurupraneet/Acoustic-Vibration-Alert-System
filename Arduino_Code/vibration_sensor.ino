#define VIBRATION_SENSOR D5

void setup() {
  Serial.begin(115200);
  pinMode(VIBRATION_SENSOR, INPUT);
  Serial.println("Vibration Sensor Started");
}

void loop() {
  int vibration = digitalRead(VIBRATION_SENSOR);

  if (vibration == LOW) {
    Serial.println("WARNING! Vibration Detected");
  }
  else {
    Serial.println("No Vibration");
  }

  delay(500);
}
