/*
 * SMART BLIND STICK - WITH SERVO
 * - Servo sweeps ultrasonic sensor left/right
 * - Buzzer ON when obstacle detected
 * - Averaging filter to ignore noise during movement
 */

#include <Servo.h>

// ========== PINS ==========
const int TRIG_PIN = 3;
const int ECHO_PIN = 2;
const int BUZZER_PIN = 5;
const int MOTOR_PIN = 6;
const int SERVO_PIN = 9;

// ========== SETTINGS ==========
const int DETECT_DISTANCE = 150; // TEST: Stop if anything under 150cm
const int IGNORE_BELOW = 3;      // Ignore readings < 3cm (noise)

// ========== SERVO ==========
Servo myServo;
int servoPos = 120; // Start at center of range (70+170)/2
int servoDir = 1;
unsigned long lastServoMove = 0;
const int SERVO_DELAY = 1; // MAX SPEED
const int SERVO_MIN = 70;  // Minimum angle
const int SERVO_MAX = 170; // Maximum angle

// ========== AVERAGING FILTER ==========
const int NUM_READINGS = 3; // Reduced for faster response
int readings[NUM_READINGS];
int readIndex = 0;
int total = 0;

void setup() {
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(MOTOR_PIN, OUTPUT);

  // Buzzer OFF at start (active-HIGH buzzer)
  digitalWrite(BUZZER_PIN, LOW);
  analogWrite(MOTOR_PIN, 0);

  // Setup servo
  myServo.attach(SERVO_PIN);
  myServo.write(105); // Start at center of range

  // Initialize readings array
  for (int i = 0; i < NUM_READINGS; i++) {
    readings[i] = 200;
  }
  total = 200 * NUM_READINGS;

  Serial.begin(9600);
  Serial.println("=== SMART BLIND STICK ===");

  // Startup beep
  digitalWrite(BUZZER_PIN, HIGH);
  delay(200);
  digitalWrite(BUZZER_PIN, LOW);
  delay(100);
  digitalWrite(BUZZER_PIN, HIGH);
  delay(200);
  digitalWrite(BUZZER_PIN, LOW);

  Serial.println("Ready! Servo: 50-160 deg");
}

// Get single distance reading
int readSensor() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH, 25000);

  if (duration == 0)
    return 200;

  int cm = duration * 0.034 / 2;

  if (cm < IGNORE_BELOW)
    return 200;

  return cm;
}

// Get averaged distance (filters noise)
int getAverageDistance() {
  total -= readings[readIndex];
  readings[readIndex] = readSensor();
  total += readings[readIndex];
  readIndex = (readIndex + 1) % NUM_READINGS;
  return total / NUM_READINGS;
}

// Move servo smoothly
void updateServo() {
  if (millis() - lastServoMove >= SERVO_DELAY) {
    lastServoMove = millis();

    servoPos += servoDir * 5; // Move 5 degrees (MAX SPEED)

    if (servoPos >= SERVO_MAX) {
      servoPos = SERVO_MAX;
      servoDir = -1;
    }
    if (servoPos <= SERVO_MIN) {
      servoPos = SERVO_MIN;
      servoDir = 1;
    }

    myServo.write(servoPos);
  }
}

void loop() {
  // Get DIRECT reading (not averaged) for immediate response
  int distance = readSensor();

  // Debug
  Serial.print("Angle:");
  Serial.print(servoPos);
  Serial.print(" Dist:");
  Serial.print(distance);
  Serial.print("cm ");

  // ========== OBSTACLE DETECTION ==========
  if (distance < DETECT_DISTANCE && distance > IGNORE_BELOW) {
    // OBSTACLE - Buzzer ON, SERVO STOPS
    digitalWrite(BUZZER_PIN, HIGH);
    analogWrite(MOTOR_PIN, 200);
    Serial.println("STOP!");
    // Servo does NOT move
  } else {
    // CLEAR - Buzzer OFF, SERVO MOVES
    digitalWrite(BUZZER_PIN, LOW);
    analogWrite(MOTOR_PIN, 0);
    updateServo();
    Serial.println("MOVE");
  }

  delay(20);
}
