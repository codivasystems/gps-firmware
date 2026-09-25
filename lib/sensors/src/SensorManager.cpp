#include "SensorManager.h"

SensorManager::SensorManager(
    IMUSensor& imu,
    GNSSSensor& gnss,
    ReedSwitchSensor& reed,
    IgnitionADCSensor& ignition
)
    : _imu(imu),
      _gnss(gnss),
      _reed(reed),
      _ignition(ignition)
{
}

bool SensorManager::begin() {
    bool result = true;
    Serial.println();
    Serial.println("=== Sensor Initialization ===");
    if (!_imu.begin()) {
        Serial.println("IMU initialization failed");
        result = false;
    }
    if (!_gnss.begin()) {
        Serial.println("GNSS initialization failed");
        result = false;
    }
    if (!_reed.begin()) {
        Serial.println("Reed switch initialization failed");
        result = false;
    }
    if (!_ignition.begin()) {
        Serial.println("Ignition ADC initialization failed");
        result = false;
    }
    Serial.println("=== Sensor Initialization Complete ===");
    Serial.println();
    return result;
}

void SensorManager::update() {
    _imu.update();
    _gnss.update();
    _reed.update();
    _ignition.update();
    // Copy current sensor data into DeviceState
    _state.imu = _imu.data();
    _state.gnss = _gnss.data();
    _state.reed = _reed.data();
    _state.ignition = _ignition.data();
}

// Individual sensor data
const IMUData& SensorManager::imu() const {
    return _imu.data();
}

const GNSSData& SensorManager::gnss() const {
    return _gnss.data();
}

const ReedSwitchData& SensorManager::reed() const {
    return _reed.data();
}

const ADCData& SensorManager::ignition() const {
    return _ignition.data();
}

// Complete device state
const DeviceState& SensorManager::state() const {
    return _state;
}

bool SensorManager::imuReady() const {
    return _imu.isReady();
}

bool SensorManager::gnssReady() const {
    return _gnss.isReady();
}

bool SensorManager::reedReady() const
{
    return _reed.isReady();
}

bool SensorManager::ignitionReady() const
{
    return _ignition.isReady();
}
