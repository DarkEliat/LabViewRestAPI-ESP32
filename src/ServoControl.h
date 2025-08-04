#pragma once
#include <ESP32Servo.h>
#include "ServoStatus.h"
#include "AutoModeParameters.h"

Servo myServo;
const int servoPin = 13;  // GPIO pin for servo control

ServoStatus currentStatus = {
    .mode = "manual",
    .position = 0
};

AutoModeParameters currentAutoModeParameters = {
    .movementDirection = AutoModeParameters::TOWARDS_0_DEGREES,
    .frequency = 1.0,
    .isLabViewWebServiceShuttingDown = false
};

inline void initializeServo()
{
    myServo.attach(servoPin);
}

inline bool isPositionOK(short int positionToCheck)
{
    return ((positionToCheck >= 0) && (positionToCheck <= 180)) ? true : false;
}

inline bool setServoPosition(short int newPosition)
{
    if(!isPositionOK(newPosition)) return false;

    myServo.write(newPosition);

    return true;
}

inline short int getServoPosition()
{
    return (short int)myServo.read();
}