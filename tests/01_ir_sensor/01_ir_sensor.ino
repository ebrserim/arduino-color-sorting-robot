const int IR_PIN = 13;

void setup() {
  pinMode(IR_PIN, INPUT);
  Serial.begin(9600);
}

void loop() {
  int sensorValue = digitalRead(IR_PIN);

  if (sensorValue == LOW) {
    Serial.println("Object detected");
  }
  else {
    Serial.println("No object");
  }

  delay(200);
}