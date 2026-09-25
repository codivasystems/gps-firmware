#pragma once

#include <Arduino.h>
#include <TinyGPS++.h>
#include "ISensor.h"
#include "SensorData.h"

class GNSSSensor : public ISensor {
public:
    GNSSSensor(HardwareSerial& serial,int rxPin,int txPin,uint32_t baudRate = 9600);
    bool begin() override;
    bool update() override;
    bool isReady() const override;
    const GNSSData& data() const;

private:
    HardwareSerial& _serial;
    int _rxPin;
    int _txPin;
    uint32_t _baudRate;
    TinyGPSPlus _gps;
    GNSSData _data;
    bool _ready = false;
};