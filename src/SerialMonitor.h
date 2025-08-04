#pragma once
#include <Arduino.h>

bool isSerialInitialized = false;

inline void initializeSerial()
{
    if(!isSerialInitialized)
        Serial.begin(115200);

    isSerialInitialized = true;
}