#include <Servo.h>

// ==================== PIN DEFINITIONS ====================

const int S0 = 4;
const int S1 = 5;
const int S2 = 6;
const int S3 = 7;
const int OUT = 8;

const int BASE_PIN = 9;
const int ARM_PIN = 10;
const int GRIPPER_PIN = 11;
const int RELAY_PIN = 12;
const int IR_PIN = 13;

const int RELAY_ON = LOW;
const int RELAY_OFF = HIGH;

// ==================== SERVO OBJECTS ====================

Servo base;
Servo arm;
Servo gripper;

// ==================== ANGLE REFERENCES ====================

const int BASE_HOME = 90;

const int ARM_UP = 90;
const int ARM_DOWN = 125;

const int GRIPPER_OPEN = 170;
const int GRIPPER_CLOSE = 70;

const int BLUE_TARGET = 10;
const int YELLOW_TARGET = 170;

// ==================== TIMING ====================

const int ACTION_DELAY = 3000;

// Conveyor travel after IR detection
const unsigned long TRAVEL_DELAY = 620;

// Waiting time after conveyor stops
const int SETTLE_TIME = 500;

const int ARM_STEP_DELAY = 80;
const int BASE_STEP_DELAY = 80;
const int GRIPPER_STEP_DELAY = 20;

const unsigned long IR_CLEAR_TIME = 100;

const int SAMPLE_COUNT = 5;
const float COLOR_THRESHOLD = 0.75;

// ==================== SYSTEM VARIABLES ====================

int currentBase = BASE_HOME;
int currentArm = ARM_UP;
int currentGripper = GRIPPER_OPEN;

bool systemRunning = false;
bool waitingForClear = false;
bool clearTiming = false;

unsigned long clearSince = 0;

// ==================== SETUP ====================

void setup() {

  Serial.begin(9600);

  pinMode(IR_PIN, INPUT);

  digitalWrite(RELAY_PIN, RELAY_OFF);
  pinMode(RELAY_PIN, OUTPUT);

  // Color sensor

  pinMode(S0, OUTPUT);
  pinMode(S1, OUTPUT);
  pinMode(S2, OUTPUT);
  pinMode(S3, OUTPUT);
  pinMode(OUT, INPUT);

  // Frequency scaling: 20%

  digitalWrite(S0, HIGH);
  digitalWrite(S1, LOW);

  // Servos

  base.attach(BASE_PIN);
  arm.attach(ARM_PIN);
  gripper.attach(GRIPPER_PIN);

  base.write(BASE_HOME);
  arm.write(ARM_UP);
  gripper.write(GRIPPER_OPEN);

  delay(ACTION_DELAY);

  Serial.println("Color Sorting Robot v1.2");
  Serial.println("System Ready - BLUE / YELLOW");
  Serial.println("Send s to START");
  Serial.println("Send x to STOP");
}

// ==================== CONVEYOR CONTROL ====================

void conveyorStart() {

  digitalWrite(RELAY_PIN, RELAY_ON);
  Serial.println("Conveyor RUN");
}

void conveyorStop() {

  digitalWrite(RELAY_PIN, RELAY_OFF);
  Serial.println("Conveyor STOP");
}

// ==================== COLOR SENSOR ====================

unsigned long readChannel(int s2, int s3) {

  digitalWrite(S2, s2);
  digitalWrite(S3, s3);

  delay(10);

  unsigned long total = 0;

  for (int i = 0; i < SAMPLE_COUNT; i++) {

    unsigned long value = pulseIn(OUT, LOW, 100000);

    if (value == 0) {
      return 0;
    }

    total += value;
  }

  return total / SAMPLE_COUNT;
}

// ==================== COLOR CLASSIFICATION ====================

int detectColor() {

  unsigned long red = readChannel(LOW, LOW);
  unsigned long green = readChannel(HIGH, HIGH);
  unsigned long blue = readChannel(LOW, HIGH);

  Serial.print("R: ");
  Serial.print(red);

  Serial.print(" | G: ");
  Serial.print(green);

  Serial.print(" | B: ");
  Serial.println(blue);

  if (red == 0 || green == 0 || blue == 0) {

    Serial.println("Invalid color measurement");
    return -1;
  }

  float ratio = (float)red / blue;

  Serial.print("R/B ratio: ");
  Serial.println(ratio, 3);

  if (ratio < COLOR_THRESHOLD) {

    Serial.println("Detected Color: YELLOW");
    return YELLOW_TARGET;
  }

  else {

    Serial.println("Detected Color: BLUE");
    return BLUE_TARGET;
  }
}

// ==================== GRADUAL MOVEMENT ====================

void moveGradually(
  Servo &motor,
  int &currentAngle,
  int targetAngle,
  int stepDelay
) {

  while (currentAngle != targetAngle) {

    if (currentAngle < targetAngle) {
      currentAngle++;
    }

    else {
      currentAngle--;
    }

    motor.write(currentAngle);

    delay(stepDelay);
  }
}

// ==================== PICK AND PLACE ====================

void pickAndPlace(int targetAngle) {

  // Keep conveyor OFF throughout the cycle

  digitalWrite(RELAY_PIN, RELAY_OFF);

  // 1. Lower arm gradually

  Serial.println("Arm descending gradually");

  moveGradually(
    arm,
    currentArm,
    ARM_DOWN,
    ARM_STEP_DELAY
  );

  delay(ACTION_DELAY);

  // 2. Close gripper gradually

  Serial.println("Gripper CLOSE");

  moveGradually(
    gripper,
    currentGripper,
    GRIPPER_CLOSE,
    GRIPPER_STEP_DELAY
  );

  delay(ACTION_DELAY);

  // 3. Lift arm directly

  Serial.println("Arm UP");

  arm.write(ARM_UP);
  currentArm = ARM_UP;

  delay(ACTION_DELAY);

  // 4. Rotate to target gradually

  Serial.print("Base target: ");
  Serial.println(targetAngle);

  moveGradually(
    base,
    currentBase,
    targetAngle,
    BASE_STEP_DELAY
  );

  delay(ACTION_DELAY);

  // 5. Open gripper gradually

  Serial.println("Gripper OPEN");

  moveGradually(
    gripper,
    currentGripper,
    GRIPPER_OPEN,
    GRIPPER_STEP_DELAY
  );

  delay(ACTION_DELAY);

  // 6. Return to conveyor gradually

  Serial.println("Base returning HOME");

  moveGradually(
    base,
    currentBase,
    BASE_HOME,
    BASE_STEP_DELAY
  );

  delay(ACTION_DELAY);

  Serial.println("Pick and Place Completed");
  Serial.println("Robot HOME");
}

// ==================== MAIN LOOP ====================

void loop() {

  // Serial commands

  while (Serial.available() > 0) {

    char command = Serial.read();

    if (command == 's' && !systemRunning) {

      if (digitalRead(IR_PIN) == LOW) {

        Serial.println("IR blocked - clear sensor before START");

      }

      else {

        systemRunning = true;

        Serial.println("System STARTED");

        if (!waitingForClear) {
          conveyorStart();
        }
      }
    }

    if (command == 'x') {

      systemRunning = false;
      clearTiming = false;

      conveyorStop();

      Serial.println("System STOPPED");
    }
  }

  if (!systemRunning) {
    return;
  }

  // Wait until robot is HOME and IR is clear

  if (waitingForClear) {

    digitalWrite(RELAY_PIN, RELAY_OFF);

    if (digitalRead(IR_PIN) == LOW) {

      clearTiming = false;
    }

    else if (!clearTiming) {

      clearTiming = true;
      clearSince = millis();
    }

    else if (millis() - clearSince >= IR_CLEAR_TIME) {

      waitingForClear = false;
      clearTiming = false;

      Serial.println("IR sensor clear");
      Serial.println("Ready for next object");

      conveyorStart();
    }

    delay(10);
    return;
  }

  // ==================== OBJECT DETECTION ====================

  if (digitalRead(IR_PIN) == LOW) {

    Serial.println("------------------------");
    Serial.println("Object detected");

    // Keep conveyor running until object reaches picking point

    Serial.print("Travel delay (ms): ");
    Serial.println(TRAVEL_DELAY);

    delay(TRAVEL_DELAY);

    // Stop conveyor at picking position

    conveyorStop();

    // Wait for object to settle

    delay(SETTLE_TIME);

    // Detect actual color

    int targetAngle = detectColor();

    if (targetAngle == BLUE_TARGET ||
        targetAngle == YELLOW_TARGET) {

      pickAndPlace(targetAngle);
    }

    else {

      systemRunning = false;

      Serial.println("Measurement failed");
      Serial.println("System STOPPED");
      Serial.println("Check sensor and clear belt before restart");

      return;
    }

    waitingForClear = true;
    clearTiming = false;

    Serial.println("Waiting for IR clearance");
  }

  delay(20);
}