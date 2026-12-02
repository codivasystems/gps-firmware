#pragma once

#include <Arduino.h>

#include "ConnectivityTypes.h"

class IConnectivityBackend;

class Connectivity
{
public:

    using EventCallback = void (*)();

    explicit Connectivity(IConnectivityBackend* backend = nullptr);
    ~Connectivity();

    // Lifecycle
    bool begin();
    void loop();
    void stop();

    // Connection
    bool connect();
    bool reconnect();
    void disconnect();

    // State
    bool connected() const;
    bool hasInternet() const;
    bool connecting() const;
    ConnectionStatus status() const;

    // Information
    ConnectionType connectionType() const;
    String ipAddress() const;
    int signalStrength() const;

    // Reliability
    void setAutoReconnect(bool enabled);
    bool autoReconnect() const;

    // Diagnostics
    String lastError() const;
    uint32_t connectedSince() const;

    // Events
    void onConnected(EventCallback callback);
    void onDisconnected(EventCallback callback);
    void onConnectionFailed(EventCallback callback);

private:

    IConnectivityBackend* _backend;

    ConnectionStatus _status;

    bool _autoReconnect;
    uint32_t _connectedSince;

    EventCallback _onConnected;
    EventCallback _onDisconnected;
    EventCallback _onConnectionFailed;

    bool _wasConnected;

    void updateState();
};