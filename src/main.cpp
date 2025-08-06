#include <Arduino.h>
#include "WiFiConnection.h"
#include "WebServerRestAPI.h"
#include "ServoControl.h"
#include "OTAFirmwareUpdate.h"

void setup() 
{
    initializeSerial();

    connectToWiFi();

    // initializeOTA();

    initializeWebServer();

    initializeServo(); 
}

void loop() 
{
    // ArduinoOTA.handle();  // Handle OTA updates
    server.handleClient();  // Handle HTTP requests

    if(currentStatus.mode == "auto") oneStepOfAutoMode();
}