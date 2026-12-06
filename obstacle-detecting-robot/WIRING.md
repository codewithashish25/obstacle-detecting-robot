# Starter wiring guide

This pin map is an assumption for an Arduino Uno-compatible board with an L293D / Motor Shield V1-compatible shield. Check the board labels before connecting anything. The project photos do not show a pin-by-pin wiring diagram.

| Part | Connect to | Notes |
| --- | --- | --- |
| Two left-side DC motors | Shield terminals M1 and M2 | Front/rear order does not matter for this sketch. |
| Two right-side DC motors | Shield terminals M3 and M4 | If a wheel turns the wrong way, reverse that motor's two wires or adjust its direction in the sketch. |
| Ultrasonic sensor TRIG | Arduino A0 | Assumes a sensor with separate TRIG and ECHO pins. |
| Ultrasonic sensor ECHO | Arduino A1 | The shield does not use these analog pins; the sketch uses them as digital I/O. |
| Ultrasonic sensor VCC | Arduino 5V | Confirm the sensor's voltage requirements. |
| Ultrasonic sensor GND | Arduino GND | Ground must be shared. |
| Servo signal | Shield SERVO 1 / Arduino D9 | The code scans to the left, center, and right. Swap the left/right angle values if the physical direction is reversed. |
| Servo power and ground | SERVO 1 power and ground pins | Confirm the servo's voltage and current requirements. |
| Motor battery | Shield motor-power input | Confirm pack voltage, polarity, motor ratings, and the shield's current limit first. |

## First power-up

1. Keep the robot's wheels raised so it cannot drive away during the first test.
2. Check that each motor is connected to the intended M1-M4 terminal and that the ultrasonic sensor's TRIG/ECHO labels match the table.
3. Use a motor battery that matches the motors and shield. Do not guess the voltage or polarity from the photos, and do not power the motors from the computer's USB port.
4. If the robot moves backward when it should move forward, swap the two wires on the affected motor or change that motor's direction in the sketch.

The [Adafruit V1-style shield documentation](https://learn.adafruit.com/adafruit-motor-shield) describes the V1 pin map and motor limits. Its L293D bridges are rated for 0.6 A continuous per bridge and 1.2 A peak; clone shields may differ, so check the markings and ratings on your own board and compare them with each motor's stall current.
