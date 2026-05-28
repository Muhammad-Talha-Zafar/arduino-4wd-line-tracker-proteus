/* 
 * 4-Wheel Line Tracking Robot - Serial Debug Version
 * Sensors: Left(A2), Center(A3), Right(10)
 * Debug: Serial Monitor (Pins 0 & 1)
 */

// --- MOTOR MAPPING ---
const int M1_IN1 = 12; const int M1_EN1 = 11; const int M1_IN2 = 4;
const int M2_IN3 = 8;  const int M2_IN4 = 7;  const int M2_EN2 = 3;
const int M3_IN1 = A4; const int M3_IN2 = A1; const int M3_EN1 = 5;
const int M4_EN2 = 6;  const int M4_IN3 = 9;  const int M4_IN4 = 13;

// --- SENSOR MAPPING ---
const int SENSOR_L = A2;
const int SENSOR_C = A3;
const int SENSOR_R = 10; // Moved from Pin 1 to Pin 10

// --- PERIPHERALS ---
const int BUTTON = 2;
const int SW1 = A0;
const int LEDS = A5;

int MAX_SPEED = 200;

void setup() {
  Serial.begin(9600); // Start the Virtual Terminal
  Serial.println("--- Robot Initializing ---");

  // Set all Motor Pins
  pinMode(M1_IN1, OUTPUT); pinMode(M1_EN1, OUTPUT); pinMode(M1_IN2, OUTPUT);
  pinMode(M2_IN3, OUTPUT); pinMode(M2_IN4, OUTPUT); pinMode(M2_EN2, OUTPUT);
  pinMode(M3_IN1, OUTPUT); pinMode(M3_IN2, OUTPUT); pinMode(M3_EN1, OUTPUT);
  pinMode(M4_EN2, OUTPUT); pinMode(M4_IN3, OUTPUT); pinMode(M4_IN4, OUTPUT);

  pinMode(LEDS, OUTPUT);
  pinMode(BUTTON, INPUT_PULLUP);
  pinMode(SENSOR_L, INPUT);
  pinMode(SENSOR_C, INPUT);
  pinMode(SENSOR_R, INPUT);

  stopRobot();
  Serial.println("Waiting for Start Button...");
  
  digitalWrite(LEDS, HIGH);
  while(digitalRead(BUTTON) == HIGH); // Wait for button press
  digitalWrite(LEDS, LOW);
  
  Serial.println("Robot Started!");
}

void loop() {
  int L = digitalRead(SENSOR_L);
  int C = digitalRead(SENSOR_C);
  int R = digitalRead(SENSOR_R);

  // Debugging sensors to Virtual Terminal
  Serial.print("Sensors: L="); Serial.print(L);
  Serial.print(" C="); Serial.print(C);
  Serial.print(" R="); Serial.println(R);

  if (C == HIGH && L == LOW && R == LOW) {
    moveForward();
  }
  else if (L == HIGH) {
    turnLeft();
  }
  else if (R == HIGH) {
    turnRight();
  }
  else if (L == LOW && C == LOW && R == LOW) {
    stopRobot();
    Serial.println("Line Lost - Stopping.");
  }
  
  delay(50); // Small delay to prevent Terminal spamming
}

void moveForward() {
  digitalWrite(M1_IN1, HIGH); digitalWrite(M1_IN2, LOW); analogWrite(M1_EN1, MAX_SPEED);
  digitalWrite(M3_IN1, HIGH); digitalWrite(M3_IN2, LOW); analogWrite(M3_EN1, MAX_SPEED);
  digitalWrite(M2_IN3, HIGH); digitalWrite(M2_IN4, LOW); analogWrite(M2_EN2, MAX_SPEED);
  digitalWrite(M4_IN3, HIGH); digitalWrite(M4_IN4, LOW); analogWrite(M4_EN2, MAX_SPEED);
}

void turnLeft() {
  // To turn left, stop left side, move right side
  stopLeftSide();
  digitalWrite(M2_IN3, HIGH); digitalWrite(M2_IN4, LOW); analogWrite(M2_EN2, MAX_SPEED);
  digitalWrite(M4_IN3, HIGH); digitalWrite(M4_IN4, LOW); analogWrite(M4_EN2, MAX_SPEED);
}

void turnRight() {
  // To turn right, stop right side, move left side
  stopRightSide();
  digitalWrite(M1_IN1, HIGH); digitalWrite(M1_IN2, LOW); analogWrite(M1_EN1, MAX_SPEED);
  digitalWrite(M3_IN1, HIGH); digitalWrite(M3_IN2, LOW); analogWrite(M3_EN1, MAX_SPEED);
}

void stopLeftSide() {
  analogWrite(M1_EN1, 0); analogWrite(M3_EN1, 0);
}

void stopRightSide() {
  analogWrite(M2_EN2, 0); analogWrite(M4_EN2, 0);
}

void stopRobot() {
  stopLeftSide();
  stopRightSide();
}