#include <Servo.h>

// Flame Sensors
#define FLAME_SENSOR_LEFT A0
#define FLAME_SENSOR_CENTER A1
#define FLAME_SENSOR_RIGHT A2

// L298N Motor Driver
#define MOTOR_L1 5
#define MOTOR_L2 6
#define MOTOR_R1 9
#define MOTOR_R2 10

// Relay and Servo
#define RELAY_PIN 7
#define SERVO_PIN 3

Servo waterServo;

// Flame threshold
#define FIRE_DETECTED_THRESHOLD 800

void setup() {

  Serial.begin(9600);

  pinMode(MOTOR_L1, OUTPUT);
  pinMode(MOTOR_L2, OUTPUT);
  pinMode(MOTOR_R1, OUTPUT);
  pinMode(MOTOR_R2, OUTPUT);

  pinMode(RELAY_PIN, OUTPUT);

  // LOW Trigger Relay OFF
  digitalWrite(RELAY_PIN, HIGH);

  waterServo.attach(SERVO_PIN);
  waterServo.write(90);

  Serial.println("Fire Fighting Robot Ready");
}

void loop() {

  int flameLeft = analogRead(FLAME_SENSOR_LEFT);
  int flameCenter = analogRead(FLAME_SENSOR_CENTER);
  int flameRight = analogRead(FLAME_SENSOR_RIGHT);

  Serial.print("Left: ");
  Serial.print(flameLeft);
  Serial.print(" Center: ");
  Serial.print(flameCenter);
  Serial.print(" Right: ");
  Serial.println(flameRight);

  if (flameCenter < FIRE_DETECTED_THRESHOLD) {

    Serial.println("Fire at Center");

    moveForward();
    delay(1000);

    stopMotors();
    activateWaterPump();
  }

  else if (flameLeft < FIRE_DETECTED_THRESHOLD) {

    Serial.println("Fire at Left");

    turnLeft();
    activateWaterPump();
  }

  else if (flameRight < FIRE_DETECTED_THRESHOLD) {

    Serial.println("Fire at Right");

    turnRight();
    activateWaterPump();
  }

  else {

    stopMotors();
    deactivateWaterPump();
  }

  delay(100);
}

// Move Forward
void moveForward() {

  digitalWrite(MOTOR_L1, HIGH);
  digitalWrite(MOTOR_L2, LOW);

  digitalWrite(MOTOR_R1, HIGH);
  digitalWrite(MOTOR_R2, LOW);
}

// Turn Left
void turnLeft() {

  digitalWrite(MOTOR_L1, LOW);
  digitalWrite(MOTOR_L2, HIGH);

  digitalWrite(MOTOR_R1, HIGH);
  digitalWrite(MOTOR_R2, LOW);

  delay(400);

  stopMotors();
}

// Turn Right
void turnRight() {

  digitalWrite(MOTOR_L1, HIGH);
  digitalWrite(MOTOR_L2, LOW);

  digitalWrite(MOTOR_R1, LOW);
  digitalWrite(MOTOR_R2, HIGH);

  delay(400);

  stopMotors();
}

// Stop Motors
void stopMotors() {

  digitalWrite(MOTOR_L1, LOW);
  digitalWrite(MOTOR_L2, LOW);

  digitalWrite(MOTOR_R1, LOW);
  digitalWrite(MOTOR_R2, LOW);
}

// Pump ON + Servo Sweep
void activateWaterPump() {

  Serial.println("Pump ON");

  // LOW Trigger Relay ON
  digitalWrite(RELAY_PIN, LOW);

  for (int pos = 60; pos <= 120; pos += 5) {
    waterServo.write(pos);
    delay(50);
  }

  for (int pos = 120; pos >= 60; pos -= 5) {
    waterServo.write(pos);
    delay(50);
  }

  delay(2000);

  digitalWrite(RELAY_PIN, HIGH);

  waterServo.write(90);
}

// Pump OFF
void deactivateWaterPump() {

  digitalWrite(RELAY_PIN, HIGH);

  waterServo.write(90);
}
