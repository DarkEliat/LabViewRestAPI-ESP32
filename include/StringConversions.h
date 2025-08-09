#pragma once
#include <Arduino.h>

inline String toLowerCase(const String& str) 
{
    String result = str;
    for (unsigned int i = 0; i < result.length(); i++) 
    {
        result[i] = static_cast<char>(tolower(result[i]));
    }
    return result;
}


