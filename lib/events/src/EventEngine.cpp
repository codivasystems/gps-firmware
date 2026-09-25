#include "EventEngine.h"


EventEngine::EventEngine(Config& config)
    : _config(config)
{
}


void EventEngine::begin() {
    Serial.println("Event engine initialized");
}

void EventEngine::update(const DeviceState& state)
{
    processIgnition(state);
    processEngine(state);
    processVehicleMovement(state);
    processOverspeed(state);
    processHarshAcceleration(state);
    processHarshBraking(state);
    processImpact(state);
    processPowerTamper(state);
    processEnclosureTamper(state);
    processGpsTamper(state);
}

// IGNITION
void EventEngine::processIgnition(const DeviceState& state) {
    if (!state.ignition.valid) {
        return;
    }
    const float voltage = state.ignition.voltage;
    const float onThreshold = _config.get<float>("events","ignition_on_threshold_voltage",10.0f);
    const float offThreshold = _config.get<float>("events","ignition_off_threshold_voltage",8.0f);
    const uint32_t onConfirmation = _config.get<uint32_t>("events","ignition_on_confirmation_ms",1000);
    const uint32_t offConfirmation = _config.get<uint32_t>("events","ignition_off_confirmation_ms",1000);
    const uint32_t now = millis();
    if (!_ignitionOn && voltage >= onThreshold) {
        if (!_ignitionOnCondition) {
            _ignitionOnCondition = true;
            _ignitionOnStartMs = now;
        }
        else if ((now - _ignitionOnStartMs) >= onConfirmation) {
            _ignitionOn = true;
            _ignitionOnCondition = false;
            triggerIgnitionOn();
        }
    }
    else {
        _ignitionOnCondition = false;
    }
    
    // IGNITION OFF
    if (_ignitionOn && voltage <= offThreshold) {
        if (!_ignitionOffCondition){
            _ignitionOffCondition = true;
            _ignitionOffStartMs = now;
        }
        else if ((now - _ignitionOffStartMs) >= offConfirmation) {
            _ignitionOn = false;
            _ignitionOffCondition = false;
            triggerIgnitionOff();
        }
    }
    else {
        _ignitionOffCondition = false;
    }
}

// ENGINE
void EventEngine::processEngine(const DeviceState& state) {
    if (!state.gnss.valid) {
        return;
    }
    const float movementThreshold =
    _config.get<float>("events","movement_speed_threshold_kmph",5.0f);
    const uint32_t startConfirmation = _config.get<uint32_t>("events", "engine_start_confirmation_ms",3000);
    const uint32_t stopConfirmation =
    _config.get<uint32_t>("events","engine_stop_confirmation_ms",5000);
    const uint32_t now = millis();
    const bool moving =
    state.gnss.speedKmph >= movementThreshold;
    
    // ENGINE START
    if (!_engineRunning && _ignitionOn && moving) {
        if (!_engineStartCondition) {
            _engineStartCondition = true;
            _engineStartStartMs = now;
        }
        else if ((now - _engineStartStartMs) >= startConfirmation){
            _engineRunning = true;
            _engineStartCondition = false;
            triggerEngineStart();
        }
    }
    else {
        _engineStartCondition = false;
    }
    // ENGINE STOP
    if (_engineRunning && !_ignitionOn && !moving) {
        if (!_engineStopCondition){
            _engineStopCondition = true;
            _engineStopStartMs = now;
        }
        else if ((now - _engineStopStartMs) >= stopConfirmation) {
            _engineRunning = false;
            _engineStopCondition = false;
            triggerEngineStop();
        }
    }
    else {
        _engineStopCondition = false;
    }
}

// VEHICLE MOVEMENT
void EventEngine::processVehicleMovement(const DeviceState& state)
{
    if (!state.gnss.valid) {
        return;
    }
    const float threshold = _config.get<float>("events","movement_speed_threshold_kmph",5.0f);
    const uint32_t movingConfirmation =
    _config.get<uint32_t>("events","moving_confirmation_ms",3000);
    const uint32_t stopConfirmation =
    _config.get<uint32_t>("events","vehicle_stop_confirmation_ms",5000);
    const uint32_t now = millis();
    const bool moving =
    state.gnss.speedKmph >= threshold;
    
    // VEHICLE MOVING
    if (!_vehicleMoving && moving) {
        if (!_movingCondition){
            _movingCondition = true;
            _movingConditionStartMs = now;
        }
        else if ((now - _movingConditionStartMs) >= movingConfirmation) {
            _vehicleMoving = true;
            _movingCondition = false;
            triggerVehicleMoving();
        }
    }
    else {
        _movingCondition = false;
    }

    // VEHICLE STOP
    if (_vehicleMoving && !moving){
        if (!_stopCondition){
            _stopCondition = true;
            _stopConditionStartMs = now;
        }
        else if ((now - _stopConditionStartMs) >= stopConfirmation) {
            _vehicleMoving = false;
            _stopCondition = false;
            triggerVehicleStop();
        }
    }
    else {
        _stopCondition = false;
    }
}

// OVERSPEED
void EventEngine::processOverspeed(const DeviceState& state) {
    if (!state.gnss.valid) {
        return;
    }
    const float limit =
    _config.get<float>("events","overspeed_limit_kmph",80.0f);
    const uint32_t confirmation =
    _config.get<uint32_t>("events","overspeed_confirmation_ms",3000);
    const uint32_t clearConfirmation =
    _config.get<uint32_t>("events","overspeed_clear_confirmation_ms",5000);
    const uint32_t now = millis();
    const bool overLimit =
    state.gnss.speedKmph >= limit;
    // OVERSPEED
    if (!_overspeed && overLimit)
    {
        if (!_overspeedCondition) {
            _overspeedCondition = true;
            _overspeedConditionStartMs = now;
        }
        else if ((now - _overspeedConditionStartMs) >= confirmation) {
            _overspeed = true;
            _overspeedCondition = false;
            triggerOverspeed();
        }
    }
    else {
        _overspeedCondition = false;
    }
    // OVERSPEED CLEARED
    if (_overspeed && !overLimit) {
        if (!_overspeedClearCondition){
            _overspeedClearCondition = true;
            _overspeedClearConditionStartMs = now;
        }
        else if ((now - _overspeedClearConditionStartMs) >= clearConfirmation){
            _overspeed = false;
            _overspeedClearCondition = false;
            triggerOverspeedCleared();
        }
    }
    else {
        _overspeedClearCondition = false;
    }
}
// HARSH ACCELERATION
void EventEngine::processHarshAcceleration(const DeviceState& state){
    if (!state.imu.valid) {
        return;
    }
    const float threshold =
    _config.get<float>("events","harsh_acceleration_mps2",3.0f);
    const uint32_t confirmation =
    _config.get<uint32_t>("events","harsh_acceleration_confirmation_ms",300);
    const uint32_t now = millis();
    const bool condition =
    state.imu.accelX >= threshold;
    if (condition)
    {
        if (!_harshAccelerationCondition){
            _harshAccelerationCondition = true;
            _harshAccelerationStartMs = now;
        }
        else if ((now - _harshAccelerationStartMs)>= confirmation) {
            triggerHarshAcceleration();
            _harshAccelerationCondition = false;
        }
    }
    else {
        _harshAccelerationCondition = false;
    }
}

// HARSH BRAKING
void EventEngine::processHarshBraking(const DeviceState& state){
    if (!state.imu.valid) {
        return;
    }
    const float threshold =
    _config.get<float>("events","harsh_braking_mps2",3.5f);
    const uint32_t confirmation =
    _config.get<uint32_t>("events","harsh_braking_confirmation_ms",300);
    const uint32_t now = millis();
    const bool condition = state.imu.accelX <= -threshold;
    if (condition)
    {
        if (!_harshBrakingCondition)
        {
            _harshBrakingCondition = true;
            _harshBrakingStartMs = now;
        }
        else if ((now - _harshBrakingStartMs)>= confirmation)
        {
            triggerHarshBraking();
            _harshBrakingCondition = false;
        }
    }
    else{
        _harshBrakingCondition = false;
    }
}

// IMPACT
void EventEngine::processImpact(const DeviceState& state)
{
    if (!state.imu.valid) {
        return;
    }
    const float threshold =
    _config.get<float>("events","impact_acceleration_mps2",8.0f);
    const uint32_t confirmation =
    _config.get<uint32_t>("events","impact_confirmation_ms",50);
    const uint32_t now = millis();
    const float magnitude = sqrt(
        (state.imu.accelX * state.imu.accelX) +
        (state.imu.accelY * state.imu.accelY) +
        (state.imu.accelZ * state.imu.accelZ)
    );
    const bool condition =
    magnitude >= threshold;
    if (condition) {
        if (!_impactCondition)
        {
            _impactCondition = true;
            _impactStartMs = now;
        }
        else if ((now - _impactStartMs) >= confirmation)
        {
            triggerImpact();
            _impactCondition = false;
        }
    }
    else
    {
        _impactCondition = false;
    }
}

// DEVICE POWER TEMPERRED
void EventEngine::processPowerTamper(const DeviceState& state)
{
    (void)state;
}

// DEVICE ENCLOSURE TAMPERRED
void EventEngine::processEnclosureTamper(const DeviceState& state)
{
    (void)state;
}

// DEVICE GPS TAMPERRED
void EventEngine::processGpsTamper(const DeviceState& state)
{
    (void)state;
}


// EVENT TRIGGERS
void EventEngine::triggerIgnitionOn()
{
    Serial.println("EVENT: IGNITION_ON");
}

void EventEngine::triggerIgnitionOff()
{
    Serial.println("EVENT: IGNITION_OFF");
}

void EventEngine::triggerEngineStart()
{
    Serial.println("EVENT: ENGINE_START");
}

void EventEngine::triggerEngineStop()
{
    Serial.println("EVENT: ENGINE_STOP");
}

void EventEngine::triggerVehicleMoving()
{
    Serial.println("EVENT: VEHICLE_MOVING");
}

void EventEngine::triggerVehicleStop()
{
    Serial.println("EVENT: VEHICLE_STOP");
}

void EventEngine::triggerOverspeed()
{
    Serial.println("EVENT: OVERSPEED");
}

void EventEngine::triggerOverspeedCleared()
{
    Serial.println("EVENT: OVERSPEED_CLEARED");
}

void EventEngine::triggerHarshAcceleration()
{
    Serial.println("EVENT: HARSH_ACCELERATION");
}

void EventEngine::triggerHarshBraking()
{
    Serial.println("EVENT: HARSH_BRAKING");
}

void EventEngine::triggerImpact()
{
    Serial.println("EVENT: IMPACT");
}

void EventEngine::triggerDevicePowerTemperred()
{
    Serial.println("EVENT: DEVICE_POWER_TEMPERRED");
}

void EventEngine::triggerDeviceEnclosureTamperred()
{
    Serial.println("EVENT: DEVICE_ENCLOSURE_TAMPERRED");
}

void EventEngine::triggerDeviceGpsTamperred()
{
    Serial.println("EVENT: DEVICE_GPS_TAMPERRED");
}