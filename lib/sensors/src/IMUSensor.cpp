#include "IMUSensor.h"

IMUSensor::IMUSensor(TwoWire& wire): _wire(wire) {}

bool IMUSensor::begin() {
    Serial.println("Initializing MPU6050...");
    if (!_mpu6050.begin(0x68, &_wire)) {
        Serial.println("MPU6050 not found");
        _ready = false;
        return false;
    }
    Serial.println("MPU6050 detected");
    _mpu6050.setAccelerometerRange(MPU6050_RANGE_8_G);
    _mpu6050.setGyroRange(MPU6050_RANGE_500_DEG);
    _mpu6050.setFilterBandwidth(MPU6050_BAND_21_HZ);
    _ready = true;
    return true;
}

bool IMUSensor::update()
{
    if (!_ready) {
        return false;
    }
    sensors_event_t acceleration;
    sensors_event_t gyro;
    sensors_event_t temperature;
    _mpu6050.getEvent(&acceleration,&gyro,&temperature);
    _data.accelX = acceleration.acceleration.x;
    _data.accelY = acceleration.acceleration.y;
    _data.accelZ = acceleration.acceleration.z;
    _data.gyroX = gyro.gyro.x;
    _data.gyroY = gyro.gyro.y;
    _data.gyroZ = gyro.gyro.z;
    _data.temperature = temperature.temperature;
    _data.valid = true;
    return true;
}

bool IMUSensor::isReady() const {
    return _ready;
}

const IMUData& IMUSensor::data() const {
    return _data;
}