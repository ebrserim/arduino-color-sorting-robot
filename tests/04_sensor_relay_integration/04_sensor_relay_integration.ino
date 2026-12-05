// Pin definitions
const int IR_PIN = 13;
const int RELAY_PIN = 12;

const int S0 = 4;
const int S1 = 5;
const int S2 = 6;
const int S3 = 7;
const int OUT = 8;

// Active-low relay
const int RELAY_ON = LOW;
const int RELAY_OFF = HIGH;

unsigned long red;
unsigned long green;
unsigned long blue;

bool objectProcessed = false;

void setup() {
  pinMode(IR_PIN, INPUT);

  digitalWrite(RELAY_PIN, RELAY_OFF);
  pinMode(RELAY_PIN, OUTPUT);

  pinMode(S0, OUTPUT);
  pinMode(S1, OUTPUT);
  pinMode(S2, OUTPUT);
  pinMode(S3, OUTPUT);
  pinMode(OUT, INPUT);

  // Frequency scaling: 20%
  digitalWrite(S0, HIGH);
  digitalWrite(S1, LOW);

  Serial.begin(9600);
}

void readColor() {
  // Red filter
  digitalWrite(S2, LOW);
  digitalWrite(S3, LOW);
  delay(10);
  red = pulseIn(OUT, LOW, 100000);

  // Green filter
  digitalWrite(S2, HIGH);
  digitalWrite(S3, HIGH);
  delay(10);
  green = pulseIn(OUT, LOW, 100000);

  // Blue filter
  digitalWrite(S2, LOW);
  digitalWrite(S3, HIGH);
  delay(10);
  blue = pulseIn(OUT, LOW, 100000);

  Serial.print("R: ");
  Serial.print(red);
  Serial.print(" | G: ");
  Serial.print(green);
  Serial.print(" | B: ");
  Serial.println(blue);

  if (red == 0 || green == 0 || blue == 0) {
    Serial.println("Invalid color measurement");
  }
}

void loop() {
  int sensorValue = digitalRead(IR_PIN);

  if (sensorValue == LOW) {
    digitalWrite(RELAY_PIN, RELAY_OFF);

    if (!objectProcessed) {
      Serial.println("Object detected");
      Serial.println("Conveyor STOP");

      delay(500);

      readColor();

      objectProcessed = true;
    }
  }
  else {
    digitalWrite(RELAY_PIN, RELAY_ON);

    if (objectProcessed) {
      Serial.println("Object removed");
      Serial.println("Conveyor RUN");
    }

    objectProcessed = false;
  }

  delay(100);
}