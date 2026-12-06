# Obstacle-Detecting Robot

A first-year electronics project: a four-wheel robot using an Arduino-compatible board, an L293D motor-driver shield, an ultrasonic distance sensor, and a servo-mounted sensor.

## What it does

The starter Arduino sketch measures the distance in front of the robot. When it detects an obstacle within 25 cm, it stops, backs up, checks left and right with the servo-mounted sensor, and turns toward the clearer side.

## Hardware shown

- Arduino-compatible board
- L293D / Motor Shield V1-compatible motor-driver shield
- Ultrasonic distance sensor
- Servo motor
- Four-wheel chassis with four DC motors
- Battery pack

## Files

- `obstacle_detecting_robot.ino` - starter Arduino sketch
- `WIRING.md` - assumed pin map and first-power-up notes
- `images/robot-annotated.jpeg` - annotated front view
- `images/robot-side-view.jpeg` - side view

## Setup

The sketch assumes an Arduino Uno-compatible board, an L293D / Motor Shield V1-compatible shield, a servo connected to SERVO 1 (D9), and an ultrasonic sensor with separate TRIG and ECHO pins connected to A0 and A1. Check `WIRING.md` against your actual connections before powering the robot.

In the Arduino IDE:

1. Install the [Adafruit Motor Shield V1 (`AFMotor`) library](https://learn.adafruit.com/adafruit-motor-shield/library-install). Use the V1 library; the V2 library is different.
2. Open `obstacle_detecting_robot.ino` and select your Arduino board and port.
3. Upload the sketch and use the Serial Monitor at 9600 baud to see distance readings.

The sketch is a new starter implementation based on the visible hardware, not the original first-year code. The exact sensor model, battery voltage, and original pin connections were not available in the photos. It has not been tested on the physical robot.

## Photos

### Annotated front view

![Annotated view showing the robot components](images/robot-annotated.jpeg)

### Side view

![Side view of the four-wheel robot](images/robot-side-view.jpeg)

## Team and sharing

This was a first-year course project. If it was completed with teammates, credit them and confirm the team and course rules allow public sharing before making the repository public.
