#include <Arduino.h>
#include "WiFiConnection.h"
#include "ServoControl.h"

void setup() 
{
    initializeSerial();

    connectToWiFi();

    initializeServo(); 
    
    delay(1000);  // wait for the servo to reach the position
}

void loop() 
{
    // Example movement pattern
    // Move from 0 to 180 degrees
    for(int position = 0; position <= 180; position += 5) 
    {
        setServoPosition(position);
        delay(10);
    }
    
    // Move from 180 to 0 degrees
    for(int position = 180; position >= 0; position -= 5) 
    {
        setServoPosition(position);
        delay(10);
    }
}