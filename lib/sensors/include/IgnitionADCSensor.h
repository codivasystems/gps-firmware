#pragma once

#include <Arduino.h>
#include "ISensor.h"
#include "SensorData.h"

class IgnitionADCSensor : public ISensor
{
public:
    explicit IgnitionADCSensor(uint8_t pin,float voltageDividerRatio = 1.0f);
    bool begin() override;
    bool update() override;
    bool isReady() const override;
    const ADCData& data() const;

private:
    uint8_t _pin;
    float _voltageDividerRatio;
    ADCData _data;
    bool _ready = false;
};