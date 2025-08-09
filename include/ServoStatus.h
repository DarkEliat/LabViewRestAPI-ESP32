#pragma once
#include <Arduino.h>

struct ServoStatus
{
    String mode;
    short int position;
};

// Project-wide current status instance
inline ServoStatus currentStatus = {
    .mode = "manual",
    .position = 0
};


