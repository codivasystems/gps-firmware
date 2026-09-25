#include "GNSSSensor.h"

GNSSSensor::GNSSSensor(HardwareSerial& serial,int rxPin,int txPin,uint32_t baudRate): 
    _serial(serial),
    _rxPin(rxPin),
    _txPin(txPin),
    _baudRate(baudRate)
{
}

bool GNSSSensor::begin()
{
    Serial.println("Initializing NEO-M8N...");
    _serial.begin(_baudRate,SERIAL_8N1,_rxPin,_txPin);
    _ready = true;
    Serial.print("NEO-M8N UART initialized at ");
    Serial.print(_baudRate);
    Serial.println(" baud");
    return true;
}

bool GNSSSensor::update() {
    if (!_ready) {
        return false;
    }
    bool receivedData = false;
    while (_serial.available()) {
        char c = _serial.read();
        if (_gps.encode(c)) {
            receivedData = true;
        }
    }
    if (!_gps.location.isValid()) {
        _data.valid = false;
        if (_gps.satellites.isValid()) {
            _data.satellites = static_cast<uint8_t>(_gps.satellites.value());
        }
        _data.ageMs = _gps.location.age();
        return receivedData;
    }
    _data.valid = true;
    _data.latitude = _gps.location.lat();
    _data.longitude = _gps.location.lng();
    if (_gps.altitude.isValid()) {
        _data.altitude = static_cast<float>(_gps.altitude.meters());
    }
    if (_gps.speed.isValid()) {
        _data.speedKmph = static_cast<float>(_gps.speed.kmph());
    }
    if (_gps.course.isValid()) {
        _data.heading = static_cast<float>(_gps.course.deg());
    }
    if (_gps.satellites.isValid()) {
        _data.satellites = static_cast<uint8_t>(_gps.satellites.value());
    }
    if (_gps.hdop.isValid()) {
        _data.hdop = static_cast<float>(_gps.hdop.hdop());
    }
    if (_gps.time.isValid()) {
        _data.hour = _gps.time.hour();
        _data.minute = _gps.time.minute();
        _data.second = _gps.time.second();
    }
    if (_gps.date.isValid()) {
        _data.year = _gps.date.year();
        _data.month = _gps.date.month();
        _data.day = _gps.date.day();
    }
    _data.ageMs = _gps.location.age();
    return receivedData;
}

bool GNSSSensor::isReady() const {
    return _ready;
}

const GNSSData& GNSSSensor::data() const {
    return _data;
}