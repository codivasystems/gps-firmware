#include "include/Connectivity.h"
#include "internal/IConnectivityBackend.h"

Connectivity::Connectivity(IConnectivityBackend* backend)
    : _backend(backend),
      _status(ConnectionStatus::Stopped),
      _autoReconnect(true),
      _connectedSince(0),
      _onConnected(nullptr),
      _onDisconnected(nullptr),
      _onConnectionFailed(nullptr),
      _wasConnected(false)
{
}

Connectivity::~Connectivity()
{
    stop();
}

bool Connectivity::begin()
{
    if (_backend == nullptr)
    {
        _status = ConnectionStatus::Failed;
        return false;
    }

    if (!_backend->begin())
    {
        _status = ConnectionStatus::Failed;

        if (_onConnectionFailed)
            _onConnectionFailed();

        return false;
    }

    _status = ConnectionStatus::Disconnected;

    return true;
}

void Connectivity::loop()
{
    if (_backend == nullptr)
        return;

    _backend->loop();

    updateState();

    if (_autoReconnect &&
        _status == ConnectionStatus::Disconnected)
    {
        connect();
    }
}

void Connectivity::stop()
{
    if (_backend)
        _backend->stop();

    _status = ConnectionStatus::Stopped;
}

bool Connectivity::connect()
{
    if (_backend == nullptr)
        return false;

    if (_backend->connected())
    {
        _status = ConnectionStatus::Connected;
        return true;
    }

    _status = ConnectionStatus::Connecting;

    if (!_backend->connect())
    {
        _status = ConnectionStatus::Failed;

        if (_onConnectionFailed)
            _onConnectionFailed();

        return false;
    }

    return true;
}

void Connectivity::disconnect()
{
    if (_backend)
        _backend->disconnect();

    if (_wasConnected)
    {
        _wasConnected = false;

        if (_onDisconnected)
            _onDisconnected();
    }

    _status = ConnectionStatus::Disconnected;
}

bool Connectivity::connected() const
{
    return _backend && _backend->connected();
}

bool Connectivity::hasInternet() const
{
    return _backend && _backend->hasInternet();
}

bool Connectivity::connecting() const
{
    return _status == ConnectionStatus::Connecting;
}

ConnectionStatus Connectivity::status() const
{
    return _status;
}

ConnectionType Connectivity::connectionType() const
{
    if (!_backend)
        return ConnectionType::None;

    return _backend->connectionType();
}

String Connectivity::ipAddress() const
{
    if (!_backend)
        return "";

    return _backend->ipAddress();
}

int Connectivity::signalStrength() const
{
    if (!_backend)
        return 0;

    return _backend->signalStrength();
}

void Connectivity::setAutoReconnect(bool enabled)
{
    _autoReconnect = enabled;
}

bool Connectivity::autoReconnect() const
{
    return _autoReconnect;
}

String Connectivity::lastError() const
{
    if (!_backend)
        return "No connectivity backend";

    return _backend->lastError();
}

uint32_t Connectivity::connectedSince() const
{
    return _connectedSince;
}

void Connectivity::onConnected(EventCallback callback)
{
    _onConnected = callback;
}

void Connectivity::onDisconnected(EventCallback callback)
{
    _onDisconnected = callback;
}

void Connectivity::onConnectionFailed(EventCallback callback)
{
    _onConnectionFailed = callback;
}

void Connectivity::updateState()
{
    if (!_backend)
        return;

    bool isConnected = _backend->connected();

    if (isConnected && !_wasConnected)
    {
        _wasConnected = true;

        _status = ConnectionStatus::Connected;
        _connectedSince = millis();

        if (_onConnected)
            _onConnected();
    }
    else if (!isConnected && _wasConnected)
    {
        _wasConnected = false;

        _status = ConnectionStatus::Disconnected;

        if (_onDisconnected)
            _onDisconnected();
    }
}