#include <Arduino.h>
#include "ConnectivityTypes.h"

class IConnectivityBackend
{
public:
    virtual ~IConnectivityBackend() = default;

    virtual bool begin() = 0;
    virtual void loop() = 0;
    virtual void stop() = 0;

    virtual bool connect() = 0;
    virtual void disconnect() = 0;

    virtual bool connected() const = 0;
    virtual bool hasInternet() const = 0;

    virtual ConnectionType connectionType() const = 0;

    virtual String ipAddress() const = 0;
    virtual int signalStrength() const = 0;

    virtual String lastError() const = 0;
};