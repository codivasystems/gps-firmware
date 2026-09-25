#pragma once

#include <Arduino.h>
#include <Config.h>

class EventConfig {
public:
    static void registerDefaults(Config& config)
    {
        // IGNITION
        config.add("events","ignition_on_threshold_voltage",10.0f);
        config.add("events","ignition_off_threshold_voltage",8.0f);
        config.add("events","ignition_on_confirmation_ms",uint32_t(1000));
        config.add("events","ignition_off_confirmation_ms",uint32_t(1000));
        // ENGINE
        config.add("events","engine_start_confirmation_ms",uint32_t(3000));
        config.add("events","engine_stop_confirmation_ms",uint32_t(5000));
        // VEHICLE MOVEMENT
        config.add("events","movement_speed_threshold_kmph",5.0f);
        config.add("events","moving_confirmation_ms",uint32_t(3000));
        config.add("events","vehicle_stop_confirmation_ms",uint32_t(5000));
        // OVERSPEED
        config.add("events","overspeed_limit_kmph",80.0f);
        config.add("events","overspeed_confirmation_ms",uint32_t(3000));
        config.add("events","overspeed_clear_confirmation_ms",uint32_t(5000));
        // HARSH ACCELERATION
        config.add("events","harsh_acceleration_mps2",3.0f);
        config.add("events","harsh_acceleration_confirmation_ms",uint32_t(300));
        // HARSH BRAKING
        config.add("events","harsh_braking_mps2",3.5f);
        config.add("events","harsh_braking_confirmation_ms",uint32_t(300));
        // IMPACT
        config.add("events","impact_acceleration_mps2",8.0f);
        config.add("events","impact_confirmation_ms",uint32_t(50));
        // DEVICE POWER TEMPERRED
        config.add("events","device_power_tamper_confirmation_ms",uint32_t(1000));
        // DEVICE ENCLOSURE TAMPERRED
        config.add("events","device_enclosure_tamper_confirmation_ms",uint32_t(500));
        // DEVICE GPS TAMPERRED
        config.add("events","device_gps_tamper_confirmation_ms",uint32_t(5000));
    }
};