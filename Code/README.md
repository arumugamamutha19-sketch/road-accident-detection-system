# Road Accident Detection and Automatic Emergency Alert System

## Project Overview

This project is an Arduino-based embedded system designed to detect possible road accidents and automatically send emergency alerts to registered contacts.

The system uses an MPU6050 accelerometer and vibration sensor to monitor accident-related conditions. GPS provides location coordinates, while the GSM module sends emergency SMS notifications and initiates calls.

## Hardware Components

- Arduino Uno
- MPU6050 Accelerometer and Gyroscope
- GPS NEO-6M Module
- GSM SIM800L Module
- Vibration Sensor
- Buzzer
- Push Button
- Buck Converter
- Battery Supply

## Technologies Used

- Embedded C
- Arduino IDE
- GPS Communication
- GSM Communication
- Sensor Interfacing

## Working Principle

1. The MPU6050 monitors acceleration and movement.
2. The vibration sensor detects vibration conditions.
3. The Arduino processes sensor readings.
4. When a possible accident condition is detected, a cancellation period is provided.
5. If not cancelled, GPS coordinates are retrieved.
6. The GSM module sends emergency SMS notifications and initiates an emergency call.

## Features

- Sensor-based accident detection prototype
- GPS location tracking
- GSM-based emergency notification
- Emergency alert cancellation button
- Buzzer indication

## Applications

- Road safety research
- Vehicle monitoring
- IoT-based transportation systems
- Emergency notification prototypes

## Future Improvements

- Improved accident detection accuracy
- Mobile application integration
- Cloud-based location monitoring
- Real-time vehicle tracking

## Project Status

Academic engineering project.

**Note:** This prototype is not a certified vehicle safety or emergency response system.

## Author

B.Tech Electronics and Communication Engineering Student
