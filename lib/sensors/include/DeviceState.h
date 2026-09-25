#pragma once
#include "SensorData.h"

struct DeviceState {
    IMUData imu;
    GNSSData gnss;
    ReedSwitchData reed;
    ADCData ignition;
};