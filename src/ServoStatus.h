#pragma once
#include <Arduino.h>

struct ServoStatus
{
    String mode;
    short int position;
};

ServoStatus currentStatus = {
    .mode = "manual",
    .position = 0
};