#pragma once

#include <Arduino.h>

enum class ConnectionStatus
{
    Stopped,
    Disconnected,
    Connecting,
    Connected,
    Failed
};

enum class ConnectionType
{
    None,
    WiFi,
    Cellular,
    Ethernet,
    Unknown
};