This project is an Arduino-based obstacle detection and alert system designed to enhance safety by detecting nearby objects and providing multi-modal feedback to the user.

The system uses an ultrasonic sensor mounted on a servo motor to perform a continuous left-to-right scanning motion, allowing the sensor to cover a wide field of view instead of a fixed forward direction. The servo motor sweeps smoothly between 0° and 180°, enabling dynamic environment scanning.

Distance measurements are obtained using the HC-SR04 ultrasonic sensor, and to improve accuracy and reduce noise, multiple readings are taken and filtered using a median-of-three algorithm. Invalid or unreliable readings are ignored to ensure stable system behavior.

Based on the detected distance, the system provides feedback through:

A buzzer, which generates different sound patterns to indicate safe, warning, and danger zones.

A vibration motor, whose intensity increases as the detected object gets closer, providing proportional tactile feedback.

The entire system is implemented using non-blocking programming techniques (based on millis()), ensuring smooth servo movement, responsive sensor readings, and simultaneous output control without delays.

This project demonstrates key embedded systems concepts such as:

Sensor integration and signal filtering

Servo motor control and angular scanning

Real-time, non-blocking task scheduling

Multi-output alert systems (audio and haptic feedback)
