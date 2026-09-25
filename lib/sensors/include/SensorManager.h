#pragma once

#include <Arduino.h>
#include "IMUSensor.h"
#include "GNSSSensor.h"
#include "ReedSwitchSensor.h"
#include "IgnitionADCSensor.h"
#include "DeviceState.h"

class SensorManager {
public:
    SensorManager(IMUSensor& imu,GNSSSensor& gnss,ReedSwitchSensor& reed,IgnitionADCSensor& ignition);
    bool begin();
    void update();
    // Individual sensor data
    const IMUData& imu() const;
    const GNSSData& gnss() const;
    const ReedSwitchData& reed() const;
    const ADCData& ignition() const;
    // Complete device state
    const DeviceState& state() const;
    // Sensor readiness
    bool imuReady() const;
    bool gnssReady() const;
    bool reedReady() const;
    bool ignitionReady() const;

private:
    IMUSensor& _imu;
    GNSSSensor& _gnss;
    ReedSwitchSensor& _reed;
    IgnitionADCSensor& _ignition;
    DeviceState _state;
};