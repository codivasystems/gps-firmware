#pragma once

#include <Arduino.h>

#include "ISensor.h"
#include "SensorData.h"

class ReedSwitchSensor : public ISensor {
public:
    explicit ReedSwitchSensor(uint8_t pin);
    bool begin() override;
    bool update() override;
    bool isReady() const override;
    const ReedSwitchData& data() const;

private:
    uint8_t _pin;
    ReedSwitchData _data;
    bool _ready = false;
};