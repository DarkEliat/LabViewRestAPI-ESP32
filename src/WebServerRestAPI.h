#pragma once
#include <WebServer.h>
#include <ArduinoJson.h>
#include "ServoStatus.h"
#include "AutoModeParameters.h"
#include "ServoControl.h"

WebServer server(80);

void initializeWebServer()
{
    server.on("/status", HTTP_GET, GET_status);
    server.on("/actuator", HTTP_POST, POST_actuator);
    server.begin();
}

void GET_status() 
{
    DynamicJsonDocument doc(128);
    JsonObject status = doc.createNestedObject("status");
    status["mode"] = currentStatus.mode;
    status["position"] = currentStatus.position;

    String response;
    serializeJson(doc, response);
    server.send(200, "application/json", response);
}

void POST_actuator()
{
    DynamicJsonDocument errorDoc(128);
    String response;

    if (!server.hasArg("plain"))
    {
        errorDoc["error"] = "Invalid request format";
        errorDoc["details"] = "Request body cannot be empty";
        serializeJson(errorDoc, response);
        server.send(400, "application/json", response);
        return;
    }

    DynamicJsonDocument receivedDoc(256);
    deserializeJson(receivedDoc, server.arg("plain"));
    
    if (!receivedDoc.containsKey("status"))
    {
        errorDoc["error"] = "Invalid request format";
        errorDoc["details"] = "The request must contain a 'status' object";
        serializeJson(errorDoc, response);
        server.send(400, "application/json", response);
        return;
    }

    JsonObject status = receivedDoc["status"];
    
    if (!status.containsKey("mode") || 
    !status.containsKey("position") || 
    !isPositionOK(status.containsKey("position")))
    {
        errorDoc["error"] = "Invalid status object format";
        errorDoc["details"] = "Status object must contain 'mode' and 'position' fields. The 'position' value must be between 0 and 180";
        serializeJson(errorDoc, response);
        server.send(400, "application/json", response);
        return;
    }

    currentStatus.mode = status["mode"].as<String>();
    currentStatus.position = constrain(status["position"].as<int>(), 0, 180);

    setServoPosition(currentStatus.position);
    
    DynamicJsonDocument responseDoc(128);
    responseDoc["response"] = "OK";
    serializeJson(responseDoc, response);
    server.send(200, "application/json", response);
}