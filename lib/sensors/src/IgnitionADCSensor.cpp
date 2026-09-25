#include "IgnitionADCSensor.h"

IgnitionADCSensor::IgnitionADCSensor(uint8_t pin,float voltageDividerRatio)
    : _pin(pin),
      _voltageDividerRatio(voltageDividerRatio)
{
}

bool IgnitionADCSensor::begin()
{
    pinMode(_pin, INPUT);
    analogReadResolution(12);
    _ready = true;
    Serial.print("Ignition ADC initialized on GPIO ");
    Serial.println(_pin);
    return true;
}

bool IgnitionADCSensor::update()
{
    if (!_ready) {
        return false;
    }
    const int rawValue = analogRead(_pin);
    const float adcVoltage = (static_cast<float>(rawValue) / 4095.0f) * 3.3f;
    _data.voltage = adcVoltage * _voltageDividerRatio;
    _data.valid = true;
    return true;
}

bool IgnitionADCSensor::isReady() const {
    return _ready;
}

const ADCData& IgnitionADCSensor::data() const {
    return _data;
}