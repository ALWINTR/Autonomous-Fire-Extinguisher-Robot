#include <Servo.h>

// ====================================================================
// FIRE EXTINGUISHER ROBOT
// - No Flame: Completely STOPPED (Idle standby)
// - Flame Detected: ONLY THEN moves forward at 145 speed,
//   runs pump continuously, and sweeps servo 0° - 180°
// ====================================================================

// --- Pin Definitions ---
// L298N Motor Driver Pins
const int ENA = 5;  // Left Motors Speed (PWM)
const int ENB = 6;  // Right Motors Speed (PWM)
const int IN1 = 7;  // Left Motor Forward
const int IN2 = 8;  // Left Motor Backward
const int IN3 = 9;  // Right Motor Forward
const int IN4 = 10; // Right Motor Backward

// Actuators & Sensors
const int SERVO_PIN = 11;       // Servo signal (Aiming nozzle)
const int RELAY_PIN = 12;       // Relay signal (Water pump control)
const int FLAME_SENSOR_PIN = 2; // Digital output D0 from flame sensor

// Objects
Servo nozzleServo;

// Speed Configuration
const int MOTOR_SPEED = 200; // Forward speed ONLY when fire is detected (0 - 255)

// Electrical Logic States
const int FLAME_DETECTED = LOW;   // Active-LOW flame sensor
const int RELAY_ON = LOW;         // Active-LOW relay module
const int RELAY_OFF = HIGH;

// State & Timing Variables
bool isPumping = false;
unsigned long flameLastSeen = 0;
const unsigned long EXTINGUISH_HOLD_TIME = 2000; // Hold time after flame disappears

// Non-blocking 0° to 180° Servo Sweep
int servoAngle = 0;
int servoDirection = 2; // 2 degrees per step
unsigned long lastServoMove = 0;
const unsigned long SERVO_STEP_INTERVAL = 15; // ms between steps (smooth sweep)

void setup() {
  Serial.begin(9600);

  // Motor Pins
  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  // Relay Pin (Safety: Ensure pump is OFF on startup)
  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, RELAY_OFF);

  // Flame Sensor Pin
  pinMode(FLAME_SENSOR_PIN, INPUT);

  // Stop motors initially (Idle standby)
  stopMotors();

  // Attach and Center Servo (90°)
  nozzleServo.attach(SERVO_PIN);
  nozzleServo.write(90);
  delay(300);

  Serial.println(F("=================================================="));
  Serial.println(F(" FIRE EXTINGUISHER ROBOT: STANDBY MODE            "));
  Serial.println(F(" - No Flame: Motors STOPPED (Waiting)             "));
  Serial.println(F(" - Flame Detected: Move Forward (Speed 145) +     "));
  Serial.println(F("                   Pump ON + 180 Sweep            "));
  Serial.println(F("=================================================="));
}

void loop() {
  // Read flame sensor (Active LOW: LOW = Flame detected)
  bool flamePresent = (digitalRead(FLAME_SENSOR_PIN) == FLAME_DETECTED);

  if (flamePresent) {
    flameLastSeen = millis();
  }

  // --- FIRE DETECTED: MOVE FORWARD + PUMP + SERVO SWEEP ---
  if (flamePresent || (isPumping && (millis() - flameLastSeen < EXTINGUISH_HOLD_TIME))) {

    // 1. ONLY move forward at speed 145 when fire is detected
    moveForward(MOTOR_SPEED);

    // 2. Start pumping continuously if not already pumping
    if (!isPumping) {
      isPumping = true;
      digitalWrite(RELAY_PIN, RELAY_ON); // Pump ON continuously
      Serial.println(F("[ALERT] Flame detected! Moving forward at 145 speed + Pump ON + 180 sweep."));
    }

    // 3. Continuously sweep servo across 0° <--> 180°
    if (millis() - lastServoMove >= SERVO_STEP_INTERVAL) {
      lastServoMove = millis();
      nozzleServo.write(servoAngle);
      servoAngle += servoDirection;

      if (servoAngle >= 180) {
        servoAngle = 180;
        servoDirection = -2; // Reverse direction (sweep back)
      } else if (servoAngle <= 0) {
        servoAngle = 0;
        servoDirection = 2;  // Forward direction
      }
    }

  } else {
    // --- NO FLAME DETECTED: COMPLETELY STOPPED (STANDBY) ---

    // Clean up when fire is extinguished
    if (isPumping) {
      isPumping = false;
      digitalWrite(RELAY_PIN, RELAY_OFF); // Turn pump OFF
      nozzleServo.write(90);               // Center nozzle
      servoAngle = 0;
      servoDirection = 2;
      Serial.println(F("[INFO] Flame extinguished. Motors STOPPED. Returning to standby."));
    }

    // Ensure everything is OFF and STILL in standby
    digitalWrite(RELAY_PIN, RELAY_OFF);
    stopMotors();          // MOTORS DO NOT MOVE WHEN NO FLAME
    nozzleServo.write(90); // Servo stays centered
    delay(20);
  }
}

// --- Movement Functions ---

void moveForward(int speed) {
  analogWrite(ENA, speed);
  analogWrite(ENB, speed);
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void stopMotors() {
  analogWrite(ENA, 0);
  analogWrite(ENB, 0);
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}
