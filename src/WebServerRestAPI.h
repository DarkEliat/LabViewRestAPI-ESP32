#pragma once
#include <WebServer.h>
#include <ArduinoJson.h>
#include "ServoStatus.h"
#include "AutoModeParameters.h"
#include "ServoControl.h"
#include "StringConversions.h"

WebServer server(80);

inline void GET_status() 
{
    DynamicJsonDocument doc(128);
    JsonObject status = doc.createNestedObject("status");
    status["mode"] = currentStatus.mode;
    status["position"] = currentStatus.position;

    String response;
    serializeJson(doc, response);
    server.send(200, "application/json", response);
}

inline void POST_actuator()
{
    DynamicJsonDocument receivedDoc(256);
    DynamicJsonDocument responseDoc(128);
    String response;

    try
    {
        if (!server.hasArg("plain"))
            throw std::runtime_error("ERROR_REQUEST_BODY_CANNOT_BE_EMPTY");

        deserializeJson(receivedDoc, server.arg("plain"));
        
        if (!receivedDoc.containsKey("status"))
            throw std::runtime_error("ERROR_REQUEST_MUST_CONTAIN_STATUS_OBJECT");
            
        JsonObject status = receivedDoc["status"];
            
        if (!status.containsKey("mode") || 
            !status.containsKey("position"))
        {
            throw std::runtime_error("ERROR_STATUS_OBJECT_MUST_CONTAIN_MODE_AND_POSITION_FIELDS");
        }
        
        if(!status.containsKey("position") || !isPositionOK(status["position"]))
            throw std::runtime_error("ERROR_POSITION_FIELD_MUST_BE_INT_BETWEEN_0_AND_180");
            
        String modeToSet = toLowerCase(status["mode"].as<String>());

        if(!isModeOK(modeToSet))
            throw std::runtime_error("ERROR_BAD_MODE");

        currentStatus.mode = modeToSet;

        if(currentStatus.mode == "manual")
        {
            currentStatus.position = status["position"];
            setServoPosition(currentStatus.position);
        }
    }
    catch(const std::exception& error)
    {
        responseDoc["response"] = error.what();
        serializeJson(responseDoc, response);
        server.send(400, "application/json", response);

        return;
    }

    responseDoc["response"] = "OK";
    serializeJson(responseDoc, response);
    server.send(200, "application/json", response);
}

inline void initializeWebServer()
{
    server.on("/status", HTTP_GET, GET_status);
    server.on("/actuator", HTTP_POST, POST_actuator);
    server.begin();
}