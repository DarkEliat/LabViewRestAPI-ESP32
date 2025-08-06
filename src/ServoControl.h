#pragma once
#include <ESP32Servo.h>
#include "ServoStatus.h"
#include "AutoModeParameters.h"

Servo myServo;
const int SERVO_PIN = 13;  // GPIO pin for servo control
const unsigned short int MIN_DECLARED_POSITION = 0;
const unsigned short int MIN_AVAILABLE_POSITION = 0;
const unsigned short int MAX_DECLARED_POSITION = 180;
const unsigned short int MAX_AVAILABLE_POSITION = 178;
const unsigned short int MOVEMENT_STEP = 3;
const unsigned short int DELAY_FOR_INCREMENTING_POSITION = 5;
const unsigned short int DELAY_FOR_DECREMENTING_POSITION = 10;


inline short int getServoPosition();
inline void updateCurrentServoStatus();


inline void initializeServo()
{
    myServo.attach(SERVO_PIN);
    myServo.write(90);  // Ustawiamy pozycję początkową na środek
    delay(100);         // Dajemy czas na zajęcie pozycji
}

inline bool isCurrentPositionMin()
{
    getServoPosition();
    
    return (currentStatus.position == MIN_AVAILABLE_POSITION) ? true : false;
}

inline bool isCurrentPositionMax()
{
    getServoPosition();
    
    return (currentStatus.position == MAX_AVAILABLE_POSITION) ? true : false;
}

inline bool isCurrentPositionOK()
{
    getServoPosition();

    return ((currentStatus.position >= MIN_DECLARED_POSITION) && (currentStatus.position <= MAX_DECLARED_POSITION)) ? true : false;
}

inline bool isPositionOK(short int positionToCheck)
{
    return ((positionToCheck >= MIN_DECLARED_POSITION) && (positionToCheck <= MAX_DECLARED_POSITION)) ? true : false;
}

inline bool isModeOK(String modeToCheck)
{
    return (modeToCheck == "manual" || modeToCheck == "auto") ? true : false;
}

inline bool setServoPosition(short int newPosition)
{
    if(!isPositionOK(newPosition)) return false;

    myServo.write(newPosition);

    return true;
}

inline short int getServoPosition()
{
    currentStatus.position = myServo.read();
    
    return currentStatus.position;
}

inline bool incrementServoPosition()
{
    if(!isCurrentPositionOK() || isCurrentPositionMax()) return false;
    
    int targetPosition;
    if((currentStatus.position + MOVEMENT_STEP) > MAX_DECLARED_POSITION)
        targetPosition = MAX_AVAILABLE_POSITION;
    else
        targetPosition = (currentStatus.position + MOVEMENT_STEP); 

    myServo.write(targetPosition);

    delay(DELAY_FOR_INCREMENTING_POSITION);

    return true;
}

inline bool decrementServoPosition()
{
    if(!isCurrentPositionOK() || isCurrentPositionMin()) return false;

    int targetPosition;
    if((currentStatus.position - MOVEMENT_STEP) < MIN_DECLARED_POSITION)
        targetPosition = MIN_AVAILABLE_POSITION;
    else
        targetPosition = (currentStatus.position - MOVEMENT_STEP);

    myServo.write(targetPosition);

    delay(DELAY_FOR_DECREMENTING_POSITION);

    return true;
}

inline void oneStepOfAutoMode()
{
    getServoPosition();

    if(currentStatus.position <= MIN_AVAILABLE_POSITION)
    {
        currentStatus.position = MIN_AVAILABLE_POSITION;
        currentAutoModeParameters.movementDirection = AutoModeParameters::TOWARDS_180_DEGREES;
    }
    else if(currentStatus.position >= MAX_AVAILABLE_POSITION)
    {
        currentStatus.position = MAX_AVAILABLE_POSITION;
        currentAutoModeParameters.movementDirection = AutoModeParameters::TOWARDS_0_DEGREES;
    }


    switch (currentAutoModeParameters.movementDirection)
    {
        case AutoModeParameters::TOWARDS_180_DEGREES:
            incrementServoPosition();
            break;
        
        case AutoModeParameters::TOWARDS_0_DEGREES:
            decrementServoPosition();
            break;
    }
}