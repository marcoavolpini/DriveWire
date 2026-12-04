#pragma once

#include <stdint.h>
#include <string.h>
#include <math.h>

struct DriveWireState {

    // motor command state
    int16_t leftMotorPwm = 0;
    int16_t rightMotorPwm = 0;

    bool boost = false;

    // sensor measurements
    float batteryVoltageV = 0.0f;
    float currentMa = 0.0f;
    float powerMw = 0.0f;

    uint16_t distanceMm = 0;
    bool distanceValid = false;

    // hardware status
    bool ina219Online = false;
    bool tofOnline = false;
    bool thermOnline = false;

    // safety flags
    bool obstacleDetected = false;
    bool faultActive = false;

    // fault critical
    float leftMotorTemp = NAN;
    float rightMotorTemp = NAN;


    // wifi stuff
    const char* ssid = "........";
    //const char* password = "........";
    bool wifiConnected = false;
    bool stationMode = true; 
    uint32_t IPaddress = 0;
    bool MDNSresponded = false;
};