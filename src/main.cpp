#include <Arduino.h>
#include <Wire.h>
#include <Config.h>
#include <IMUSensor.h>
#include <GNSSSensor.h>
#include <ReedSwitchSensor.h>
#include <IgnitionADCSensor.h>
#include <SensorManager.h>
#include <EventConfig.h>
#include <EventEngine.h>

Config config;

// Sensors
IMUSensor imu(Wire);
GNSSSensor gnss(Serial2,16,17,9600);
ReedSwitchSensor reed(27);
IgnitionADCSensor ignition(34,4.0f);
// ------------------------------------------------------------
// Ignition ADC
//
// IMPORTANT:
// Change GPIO and divider ratio to match your actual
// ignition ADC circuit.
//
// Example:
// Vehicle ignition = 12V
// ADC pin voltage  = 3V
// Divider ratio     = 4.0
// ------------------------------------------------------------

// Sensor Manager
SensorManager sensors(imu,gnss,reed,ignition);

// Event Engine
EventEngine events(config);

// Setup
void setup()
{
    Serial.begin(115200);
    delay(1000);
    Serial.println("================================");
    Serial.println(" Automotive IoT Device");
    Serial.println("================================");
    
    Wire.begin(21,22); // I2C

    // Event configuration
    EventConfig::registerDefaults(config);
    config.load();

    sensors.begin(); // Sensors
    events.begin(); // Event engine
    config.print(); // Print configuration    
}

// Main loop
void loop()
{
    sensors.update(); // Update all sensors
    const DeviceState& state = sensors.state(); // Get complete current device state
    events.update(state); // Process all events
    delay(1000);
}