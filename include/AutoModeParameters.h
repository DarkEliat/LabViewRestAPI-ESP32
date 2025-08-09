#pragma once

struct AutoModeParameters
{
    enum MovementDirections
    {
        TOWARDS_0_DEGREES,
        TOWARDS_180_DEGREES
    };
    MovementDirections movementDirection;
    double frequency;
    bool isLabViewWebServiceShuttingDown;
};

// Project-wide current parameters instance
inline AutoModeParameters currentAutoModeParameters = {
    .movementDirection = AutoModeParameters::TOWARDS_0_DEGREES,
    .frequency = 1.0,
    .isLabViewWebServiceShuttingDown = false
};


