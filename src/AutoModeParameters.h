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