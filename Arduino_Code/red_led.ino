#define RED_LED D2

void setup() {
  pinMode(RED_LED, OUTPUT);
}

void loop() {
  digitalWrite(RED_LED, HIGH);
  delay(1000);

  digitalWrite(RED_LED, LOW);
  delay(1000);
}
