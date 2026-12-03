const int S0 = 4;
const int S1 = 5;
const int S2 = 6;
const int S3 = 7;
const int OUT = 8;

unsigned long red;
unsigned long green;
unsigned long blue;

void setup() {
  pinMode(S0, OUTPUT);
  pinMode(S1, OUTPUT);
  pinMode(S2, OUTPUT);
  pinMode(S3, OUTPUT);
  pinMode(OUT, INPUT);

  // Set frequency scaling to 20%
  digitalWrite(S0, HIGH);
  digitalWrite(S1, LOW);

  Serial.begin(9600);
}

void loop() {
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

  delay(500);
}