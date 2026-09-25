#include "ReedSwitchSensor.h"

ReedSwitchSensor::ReedSwitchSensor(uint8_t pin): _pin(pin) {}

bool ReedSwitchSensor::begin() {
    pinMode(_pin, INPUT_PULLUP);
    _ready = true;
    Serial.print("Reed switch initialized on GPIO ");
    Serial.println(_pin);
    return true;
}

bool ReedSwitchSensor::update() {
    if (!_ready) {
        return false;
    }
    _data.active = (digitalRead(_pin) == LOW);
    _data.valid = true;
    return true;
}

bool ReedSwitchSensor::isReady() const
{
    return _ready;
}

const ReedSwitchData& ReedSwitchSensor::data() const
{
    return _data;
}