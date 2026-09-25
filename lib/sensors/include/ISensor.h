#pragma once

class ISensor {
public:
    virtual bool begin() = 0;
    virtual bool update() = 0;
    virtual bool isReady() const = 0;
    virtual ~ISensor() {}
};