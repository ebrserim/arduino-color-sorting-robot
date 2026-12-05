const int RELAY_PIN = 12;

const int RELAY_ON = LOW;
const int RELAY_OFF = HIGH;

void setup() {
  digitalWrite(RELAY_PIN, RELAY_OFF);
  pinMode(RELAY_PIN, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  digitalWrite(RELAY_PIN, RELAY_ON);
  Serial.println("Relay ON - Conveyor RUN");
  delay(5000);

  digitalWrite(RELAY_PIN, RELAY_OFF);
  Serial.println("Relay OFF - Conveyor STOP");
  delay(5000);
}