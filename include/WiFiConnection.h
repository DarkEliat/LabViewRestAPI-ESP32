#pragma once
#include <WiFi.h>
#include "SerialMonitor.h"
// User-provided credentials header (ignored by Git); see include/WiFiCredentials.h.example
#include "WiFiCredentials.h"

inline void connectToWiFi()
{
    WiFi.begin(WiFiCredentials::ssid, WiFiCredentials::password);

    Serial.print("Connecting to WiFi '");
    Serial.print(WiFiCredentials::ssid);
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