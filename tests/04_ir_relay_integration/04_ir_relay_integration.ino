const int IR_PIN = 13;
const int RELAY_PIN = 12;

const int RELAY_ON = LOW;
const int RELAY_OFF = HIGH;

void setup() {
  pinMode(IR_PIN, INPUT);

  digitalWrite(RELAY_PIN, RELAY_OFF);
  pinMode(RELAY_PIN, OUTPUT);

  Serial.begin(9600);
}

void loop() {
  int sensorValue = digitalRead(IR_PIN);

  if (sensorValue == LOW) {
    digitalWrite(RELAY_PIN, RELAY_OFF);
    Serial.println("Object detected - Conveyor STOP");
  }
  else {
    digitalWrite(RELAY_PIN, RELAY_ON);
    Serial.println("No object - Conveyor RUN");
  }

  delay(100);
}