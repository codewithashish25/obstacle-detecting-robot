#include <AFMotor.h>
#include <Servo.h>

/*
 * Starter sketch for an Arduino Uno-compatible board and an L293D / Motor
 * Shield V1-compatible shield. The original Arduino sketch was not available;
 * this is a new example implementation for the photographed robot.
 *
 * Assumed wiring:
 *   Ultrasonic TRIG -> A0, ECHO -> A1
 *   Scanning servo signal -> shield SERVO 1 (D9)
 *   Left motors -> M1 and M2; right motors -> M3 and M4
 */

const uint8_t TRIG_PIN = A0;
const uint8_t ECHO_PIN = A1;
const uint8_t SERVO_PIN = 9;

const int SERVO_CENTER = 90;
const int SERVO_LEFT = 145;
const int SERVO_RIGHT = 35;

const int OBSTACLE_DISTANCE_CM = 25;
const uint8_t MOTOR_SPEED = 150;  // 0 to 255
const unsigned long ECHO_TIMEOUT_US = 25000UL;

AF_DCMotor leftFront(1, MOTOR12_8KHZ);
AF_DCMotor leftRear(2, MOTOR12_8KHZ);
AF_DCMotor rightFront(3, MOTOR34_8KHZ);
AF_DCMotor rightRear(4, MOTOR34_8KHZ);
Servo scanServo;

void setMotorSpeeds(uint8_t speed)
{
  leftFront.setSpeed(speed);
  leftRear.setSpeed(speed);
  rightFront.setSpeed(speed);
  rightRear.setSpeed(speed);
}

void stopRobot()
{
  leftFront.run(RELEASE);
  leftRear.run(RELEASE);
  rightFront.run(RELEASE);
  rightRear.run(RELEASE);
}

void moveForward()
{
  leftFront.run(FORWARD);
  leftRear.run(FORWARD);
  rightFront.run(FORWARD);
  rightRear.run(FORWARD);
}

void moveBackward()
{
  leftFront.run(BACKWARD);
  leftRear.run(BACKWARD);
  rightFront.run(BACKWARD);
  rightRear.run(BACKWARD);
}

void turnLeft()
{
  leftFront.run(BACKWARD);
  leftRear.run(BACKWARD);
  rightFront.run(FORWARD);
  rightRear.run(FORWARD);
}

void turnRight()
{
  leftFront.run(FORWARD);
  leftRear.run(FORWARD);
  rightFront.run(BACKWARD);
  rightRear.run(BACKWARD);
}

float readDistanceCm()
{
  unsigned long duration;

  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  duration = pulseIn(ECHO_PIN, HIGH, ECHO_TIMEOUT_US);
  if (duration == 0) {
    return 0.0f;  // No echo: treat the distance as unknown, not clear.
  }

  return (float)duration / 58.0f;
}

float lookInDirection(int angle)
{
  scanServo.write(angle);
  delay(350);  // Allow the servo to reach the requested angle.
  return readDistanceCm();
}

void setup()
{
  Serial.begin(9600);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  digitalWrite(TRIG_PIN, LOW);

  setMotorSpeeds(MOTOR_SPEED);
  stopRobot();

  scanServo.attach(SERVO_PIN);
  scanServo.write(SERVO_CENTER);
  delay(500);

  Serial.println("Obstacle-detecting robot ready.");
}

void loop()
{
  float frontDistance;
  float leftDistance;
  float rightDistance;

  scanServo.write(SERVO_CENTER);
  delay(120);
  frontDistance = readDistanceCm();

  Serial.print("Front distance (cm): ");
  Serial.println(frontDistance);

  if (frontDistance > OBSTACLE_DISTANCE_CM) {
    moveForward();
    delay(60);
    return;
  }

  stopRobot();
  delay(120);
  moveBackward();
  delay(220);
  stopRobot();
  delay(120);

  leftDistance = lookInDirection(SERVO_LEFT);
  rightDistance = lookInDirection(SERVO_RIGHT);
  scanServo.write(SERVO_CENTER);
  delay(120);

  Serial.print("Left distance (cm): ");
  Serial.println(leftDistance);
  Serial.print("Right distance (cm): ");
  Serial.println(rightDistance);

  if (leftDistance > rightDistance && leftDistance > OBSTACLE_DISTANCE_CM) {
    turnLeft();
    delay(350);
  } else if (rightDistance > OBSTACLE_DISTANCE_CM) {
    turnRight();
    delay(350);
  } else {
    // Both sides appear blocked or returned no echo; turn to try another path.
    turnRight();
    delay(550);
  }

  stopRobot();
  delay(100);
}
