#define SOUND_SENSOR D6

void setup() {
  Serial.begin(115200);
  pinMode(SOUND_SENSOR, INPUT);
  Serial.println("Sound Sensor Started");
}

void loop() {
  int sound = digitalRead(SOUND_SENSOR);

  if (sound == LOW) {
    Serial.println("WARNING! Loud Sound Detected");
  }
  else {
    Serial.println("Normal Sound Level");
  }

  delay(500);
}
