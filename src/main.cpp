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
    // ArduinoOTA.handle();  // Handle OTA updates

    initializeWebServer();
    xTaskCreatePinnedToCore(
        handleHttpTask,    // funkcja taska
        "HTTP_REST_API",   // nazwa
        4096,              // wielkość stosu
        nullptr,           // parametry
        1,                 // priorytet
        &httpTaskHandle,   // uchwyt
        0                  // rdzeń: 0 (WiFi core), 1 (Arduino loop core)
      );

    initializeServo(); 
}

void loop() 
{
    if(currentStatus.mode == "auto") oneStepOfAutoMode();
}