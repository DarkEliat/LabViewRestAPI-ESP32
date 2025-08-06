#pragma once
#include <WiFi.h>
#include "SerialMonitor.h"

static const char* ssid = "LabViewRestAPI";
static const char* password = "LabViewRestAPI-ESP32";

inline void connectToWiFi()
{
    WiFi.begin(ssid, password);

    Serial.print("Connecting to WiFi '");
    Serial.print(ssid);
    Serial.print("'");
    while (WiFi.status() != WL_CONNECTED)
    {
        delay(500);
        Serial.print(".");
    }

    Serial.println("\nConnected!");
    Serial.print("ESP32 IP: ");
    Serial.println(WiFi.localIP());
}