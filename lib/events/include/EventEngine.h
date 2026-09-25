#pragma once

#include <Arduino.h>
#include <Config.h>

#include "DeviceState.h"


class EventEngine {

public:
    explicit EventEngine(Config& config);
    void begin();
    void update(const DeviceState& state);

private:
    Config& _config;
    bool _ignitionOn = false;
    bool _engineRunning = false;
    bool _vehicleMoving = false;
    bool _overspeed = false;
    bool _ignitionOnCondition = false;
    uint32_t _ignitionOnStartMs = 0;
    bool _ignitionOffCondition = false;
    uint32_t _ignitionOffStartMs = 0;
    bool _engineStartCondition = false;
    uint32_t _engineStartStartMs = 0;
    bool _engineStopCondition = false;
    uint32_t _engineStopStartMs = 0;
    bool _movingCondition = false;
    uint32_t _movingConditionStartMs = 0;
    bool _stopCondition = false;
    uint32_t _stopConditionStartMs = 0;
    bool _overspeedCondition = false;
    uint32_t _overspeedConditionStartMs = 0;
    bool _overspeedClearCondition = false;
    uint32_t _overspeedClearConditionStartMs = 0;
    bool _harshAccelerationCondition = false;
    uint32_t _harshAccelerationStartMs = 0;
    bool _harshBrakingCondition = false;
    uint32_t _harshBrakingStartMs = 0;
    bool _impactCondition = false;
    uint32_t _impactStartMs = 0;
    bool _powerTampered = false;
    bool _enclosureTampered = false;
    bool _gpsTampered = false;
    bool _powerTamperCondition = false;
    uint32_t _powerTamperStartMs = 0;
    bool _enclosureTamperCondition = false;
    uint32_t _enclosureTamperStartMs = 0;
    bool _gpsTamperCondition = false;
    uint32_t _gpsTamperStartMs = 0;
    
    // Event Processing
    void processIgnition(const DeviceState& state);
    void processEngine(const DeviceState& state);
    void processVehicleMovement(const DeviceState& state);
    void processOverspeed(const DeviceState& state);
    void processHarshAcceleration(const DeviceState& state);
    void processHarshBraking(const DeviceState& state);
    void processImpact(const DeviceState& state);
    void processPowerTamper(const DeviceState& state);
    void processEnclosureTamper(const DeviceState& state);
    void processGpsTamper(const DeviceState& state);
    
    // Event Triggers
    void triggerIgnitionOn();
    void triggerIgnitionOff();
    void triggerEngineStart();
    void triggerEngineStop();
    void triggerVehicleMoving();
    void triggerVehicleStop();
    void triggerOverspeed();
    void triggerOverspeedCleared();
    void triggerHarshAcceleration();
    void triggerHarshBraking();
    void triggerImpact();
    void triggerDevicePowerTemperred();
    void triggerDeviceEnclosureTamperred();
    void triggerDeviceGpsTamperred();
};