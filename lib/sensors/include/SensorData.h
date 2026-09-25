#pragma once

#include <Arduino.h>

// IMU
struct IMUData {
    float accelX = 0.0f;
    float accelY = 0.0f;
    float accelZ = 0.0f;
    float gyroX = 0.0f;
    float gyroY = 0.0f;
    float gyroZ = 0.0f;
    float temperature = 0.0f;
    bool valid = false;
};

// GNSS
struct GNSSData {
    bool valid = false;
    double latitude = 0.0;
    double longitude = 0.0;
    float altitude = 0.0f;
    float speedKmph = 0.0f;
    float heading = 0.0f;
    uint8_t satellites = 0;
    uint8_t fixType = 0;
    float hdop = 0.0f;
    uint8_t hour = 0;
    uint8_t minute = 0;
    uint8_t second = 0;
    uint16_t year = 0;
    uint8_t month = 0;
    uint8_t day = 0;
    uint32_t ageMs = 0;
};

// Reed Switch
struct ReedSwitchData {
    bool active = false;
    bool valid = false;
};

// Ignition ADC
struct ADCData {
    float voltage = 0.0f;
    bool valid = false;
};
