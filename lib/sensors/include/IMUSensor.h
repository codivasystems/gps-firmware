#pragma once

#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>
#include "ISensor.h"
#include "SensorData.h"

class IMUSensor : public ISensor {
public:
    IMUSensor(TwoWire& wire = Wire);
    bool begin() override;
    bool update() override;
    bool isReady() const override;
    const IMUData& data() const;

private:
    TwoWire& _wire;
    Adafruit_MPU6050 _mpu6050;
    IMUData _data;
    bool _ready = false;
};