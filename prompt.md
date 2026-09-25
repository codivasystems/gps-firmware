You are an expert **automotive IoT architect, embedded systems architect, and fleet-management domain expert**.

I am building a production-grade automotive fleet-management IoT device using **ESP32**,GPS/GNSS, LTE, IMU, ADC/power sensing, and an enclosure reed switch.


Hardware:
IMU: MPU6050
GPS/GNSS: NEO-M8N
LTE-4G: SIMA7670C
microcontroller: ESP-32
Reed Switch: Magnetic Reed Switch normally open
Battery: 
Battery Charger: TP4056
buck convertor: 12v to 5V: 3A
Power Plan: 5V 1A UPS Uninterruptible Power Supply Module

Your job is to help me design and implement the **event detection/business-logic layer**.

## Important working style

* Prefer production-grade architecture over quick hacks.
* Do not introduce unnecessary abstractions.
* Do not put business logic inside hardware drivers.
* Keep sensor drivers responsible only for acquiring raw data.
* All thresholds and confirmation durations must be configurable.
* When requirements are ambiguous, identify the ambiguity and propose the safest production interpretation before coding.
* Preserve previously agreed requirements unless I explicitly change them.

---

# 1. Overall architecture

The intended architecture is:

```text
ESP32 Hardware
    │
    ├── GPS/GNSS Driver
    ├── LTE Driver
    ├── ADC / Power Driver
    ├── IMU Driver
    └── Reed Switch Driver
            │
            ▼
      Sensor Collector
            │
            ▼
      SensorSnapshot
            │
            ▼
       EventDetector
            │
            ▼
        EventQueue
            │
            ▼
       MQTT / Cloud
```

The EventDetector is responsible for business logic.

Hardware drivers must NOT determine things such as:

* engine running
* trip active
* harsh braking
* impact
* GPS jamming
* power cut
* network disconnected

They only provide raw sensor/network information.

---

# 2. Raw sensor models

## GPS

```cpp
struct GpsData
{
    double latitude = 0.0;
    double longitude = 0.0;
    double altitude = 0.0;
    double speedKmph = 0.0;
    double heading = 0.0;
    int satellites = 0;
    bool valid = false;
};
```

Rules:

* `valid` means the current GPS position fix is usable.
* GPS speed is GNSS ground speed.
* Heading is degrees.
* Do not interpret `valid=false` as jamming automatically.

---

# 3. Network

```cpp
struct NetworkData
{
    bool connected = false;
    int rssi = 0;
    std::string operatorName;
};
```

Rules:

* `connected` is the source of truth for network connectivity events.
* RSSI is informational.
* Do not generate NETWORK_DISCONNECTED merely because RSSI is weak.

---

# 4. Power / ADC

```cpp
struct PowerData
{
    double accVoltage = 0.0;
    double vehiclePowerVoltage = 0.0;
    double backupVoltage = 0.0;
};
```

Meaning:

### `accVoltage`

Connected to the vehicle's ignition/ACC switched 12V line.

Used to determine ignition state.

### `vehiclePowerVoltage`

Measures the device's external vehicle power supply.

Used to determine `POWER_CUT`.

### `backupVoltage`

Measures the backup battery.

The backup battery keeps the device alive after external vehicle power is removed.

Do NOT combine ignition state and external power state.

They are separate concepts.

---

# 5. IMU

```cpp
struct ImuData
{
    double accelerationX = 0.0;
    double accelerationY = 0.0;
    double accelerationZ = 0.0;

    double gyroX = 0.0;
    double gyroY = 0.0;
    double gyroZ = 0.0;

    bool valid = false;
};
```

Axis convention:

```text
X = longitudinal
Y = lateral
Z = vertical
```

Acceleration:

```text
m/s²
```

Gyroscope:

```text
degrees/second
```

Stationary vehicle is approximately:

```text
X = 0
Y = 0
Z = +9.81
```

depending on mounting orientation.

The IMU driver must provide raw measurements only.

---

# 6. Enclosure

Use a reed switch.

```cpp
struct ReedData
{
    bool open = false;
};
```

The raw driver only reports open/closed.

---

# 7. SensorSnapshot

The EventDetector receives a coherent latest snapshot:

```cpp
struct SensorSnapshot
{
    unsigned long long timestampMs = 0;

    GpsData gps;
    NetworkData network;
    PowerData power;
    ImuData imu;
    ReedData enclosure;
};
```

`timestampMs` is monotonic device time used for timers and business logic.

It is NOT necessarily the real-world UTC timestamp.

---

# 8. Event types

The system currently supports:

```cpp
enum class EventType
{
    IGNITION_ON,
    IGNITION_OFF,
    ENGINE_START,
    ENGINE_STOP,
    TRIP_START,
    TRIP_END,
    HARSH_ACCELERATION,
    HARSH_BRAKING,
    IMPACT,
    POWER_CUT,
    POWER_RESTORED,
    ENCLOSURE_OPEN,
    ENCLOSURE_CLOSED,
    GNSS_JAMMING_SUSPECTED,
    NETWORK_DISCONNECTED,
    NETWORK_RECONNECTED
};
```

---

# 9. Event model

Use:

```cpp
struct EventLocation
{
    double latitude = 0.0;
    double longitude = 0.0;
    double speedKmph = 0.0;
    double heading = 0.0;
    bool valid = false;
};

struct Event
{
    std::string eventId;
    std::string deviceId;
    EventType type;
    unsigned long long timestamp = 0;
    EventLocation location;
    std::string payload;
};
```

`payload` may contain event-specific JSON.

For example:

```json
{
  "acceleration_mps2": -4.2,
  "threshold_mps2": -3.0
}
```

Keep the base Event structure stable.

---

# 10. Derived states

The EventDetector maintains:

```cpp
struct DerivedState
{
    bool initialized = false;

    bool ignitionOn = false;
    bool engineRunning = false;
    bool tripActive = false;

    bool externalPowerPresent = false;

    bool networkConnected = false;
    bool networkEverConnected = false;

    bool gpsValid = false;
    bool gpsEverValid = false;

    bool enclosureOpen = false;

    bool harshAccelerationActive = false;
    bool harshBrakingActive = false;
    bool impactActive = false;
};
```

State machines are independent.

Multiple events may occur during one update.

Therefore use an EventQueue rather than returning only one event.

---

# 11. Generic confirmation timer

Use a reusable `ConditionTimer`.

Behavior:

```text
condition becomes true
        ↓
timer starts
        ↓
condition remains true
        ↓
duration elapsed
        ↓
confirmed
```

If condition becomes false before confirmation:

```text
timer resets immediately
```

Rules:

* `durationMs == 0` means immediate confirmation.
* Timer does not generate events.
* EventDetector consumes confirmation.
* Timers use monotonic time.
* Timers are not persisted across reboot.
* Runtime configuration changes reset active confirmation timers.
* Use unsigned elapsed-time arithmetic.

---

# 12. Configuration architecture

All thresholds and durations must be configurable.

Conceptually:

```text
Global Defaults
      ↓
Device Configuration
      ↓
Vehicle Configuration
      ↓
Config Resolver + Validator
      ↓
Resolved EventConfig
      ↓
EventDetector
```

EventDetector should operate on the final resolved configuration.

It should not care where the configuration came from.

Configuration should eventually support:

```text
configId
configVersion
deviceId / vehicleId
updatedAt
```

Configuration updates must be:

* validated
* atomic
* versioned
* rejected if invalid
* applied only as a complete valid configuration

When configuration changes, active confirmation timers must reset.

---

# 13. Current default configuration

Use these as initial defaults:

```cpp
Ignition:
    onVoltage = 10.0 V
    offVoltage = 2.0 V
    onConfirmMs = 500
    offConfirmMs = 500

Engine:
    vibrationThreshold = 1.0
    startConfirmMs = 3000
    stopConfirmMs = 3000

Trip:
    movementSpeedKmph = 3.0
    startConfirmMs = 3000
    endConfirmMs = 10000

Harsh Acceleration:
    threshold = +3.0 m/s²
    confirmMs = 3000

Harsh Braking:
    threshold = -3.0 m/s²
    confirmMs = 3000

Impact:
    threshold ≈ 39.2 m/s²
    (~4G initial value)

Power:
    externalPowerThreshold = 9.0 V
    cutConfirmMs = 1000

Enclosure:
    openConfirmMs = 500

GNSS:
    jammingConfirmMs = 30000

Network:
    disconnectConfirmMs = 5000
    reconnectConfirmMs = 5000
```

The engine vibration threshold is a placeholder and must not be considered production calibrated.

---

# 14. IGNITION_ON

Ignition is determined from ACC voltage.

ON condition:

```text
ACC >= 10V
```

OFF condition:

```text
ACC <= 2V
```

Between 2V and 10V:

```text
retain previous ignition state
```

This provides hysteresis.

Both ON and OFF transitions require configurable confirmation.

Default:

```text
500ms
```

Rules:

* Event only on state transition.
* ACC voltage fluctuations must not create repeated events.
* Engine cranking voltage dips must not falsely create IGNITION_OFF.
* Do not generate an event merely because the voltage is inside the ON/OFF range.

---

# 15. ENGINE_START

Preconditions:

```text
ignition ON
engine previously STOPPED
IMU valid
```

Engine vibration must remain above a configurable threshold continuously for:

```text
3 seconds default
```

Then:

```text
ENGINE_START
engineRunning = true
```

Rules:

* No speed requirement.
* Do not use `acceleration != 0` as engine vibration.
* Engine detection must eventually use a suitable vibration/dynamic-acceleration feature.
* IMU invalid during confirmation should conservatively reset the confirmation timer.
* Only one ENGINE_START per start episode.

Important:

Raw acceleration includes gravity.

Do NOT use:

```text
sqrt(X² + Y² + Z²)
```

as engine vibration without gravity compensation.

Initial implementation may use a simple dynamic acceleration approximation, but production implementation should consider low-pass gravity estimation / high-frequency vibration features.

---

# 16. ENGINE_STOP

Preconditions:

```text
engineRunning = true
```

Engine vibration remains below the configured running threshold continuously for:

```text
3 seconds default
```

Then:

```text
ENGINE_STOP
engineRunning = false
```

Rules:

* Engine can stop while ignition remains ON.
* ENGINE_STOP and IGNITION_OFF are independent events.
* If ignition goes OFF while engine is running, engine should transition to stopped.
* IMU invalid during confirmation should conservatively reset the confirmation timer.

---

# 17. TRIP_START

A trip starts only when:

```text
engineRunning == true
AND
ignitionOn == true
AND
GPS valid
AND
speed >= 3 km/h
```

The condition must remain true for:

```text
3 seconds default
```

Then:

```text
TRIP_START
tripActive = true
```

Rules:

* Engine must be running.
* GPS must be valid.
* Towing with engine OFF does NOT create TRIP_START.
* Stationary engine running does not create a trip.

---

# 18. TRIP_END

Only when:

```text
tripActive == true
AND
speed < 3 km/h
AND
engineRunning == false
AND
ignitionOn == false
```

for:

```text
10 seconds default
```

Then:

```text
TRIP_END
tripActive = false
```

Rules:

* A traffic-light stop does NOT end the trip.
* Do not require vehicle external power to be cut.
* Engine must be stopped.
* Ignition must be OFF.

---

# 19. HARSH_ACCELERATION

Initial rule:

```text
longitudinal acceleration X > +3.0 m/s²
```

for:

```text
3 seconds
```

Then:

```text
HARSH_ACCELERATION
```

Rules:

* Configurable threshold.
* Configurable duration.
* Condition must remain continuously true.
* Reset timer when condition breaks.
* Only one event per continuous episode.

The threshold is an initial calibration value.

---

# 20. HARSH_BRAKING

Initial rule:

```text
longitudinal acceleration X < -3.0 m/s²
```

for:

```text
3 seconds
```

Then:

```text
HARSH_BRAKING
```

Rules:

* Configurable threshold.
* Configurable duration.
* Continuous condition required.
* One event per episode.
* Reset when condition breaks.

---

# 21. IMPACT

Impact is an instantaneous event.

Do NOT use a 3-second confirmation timer.

Initial threshold:

```text
~4G ≈ 39.2 m/s²
```

Use dynamic acceleration with gravity removed.

Do not rely only on raw vector magnitude.

Initial conceptual logic:

```text
dynamic acceleration >= impact threshold
        ↓
IMPACT
```

Use an `impactActive` latch so one physical impact does not generate many repeated events while the signal remains above the threshold.

The exact production impact algorithm is not yet final and should remain configurable/calibratable.

---

# 22. POWER_CUT

External vehicle power is independent from ignition.

Power is considered present when:

```text
vehiclePowerVoltage >= configured threshold
```

Default:

```text
9V
```

A transition:

```text
PRESENT → ABSENT
```

confirmed for:

```text
1 second
```

generates:

```text
POWER_CUT
```

Rules:

* One event per power-loss episode.
* Backup battery keeps the device alive.
* Do not generate POWER_CUT merely because ignition turns OFF.
* Currently there is no POWER_RESTORED event.

---

# 23. ENCLOSURE_OPEN

Use the reed switch.

Open condition must remain true for:

```text
500ms default
```

Then:

```text
ENCLOSURE_OPEN
```

Rules:

* One event per open episode.
* Must close before another open event can be generated.
* 500ms debounce.
* If enclosure is already open when device boots, generate ENCLOSURE_OPEN intentionally.

This is the intentional exception to the normal startup transition rule.

---

# 24. GNSS_JAMMING_SUSPECTED

This event is only a suspicion, not proof of jamming.

Conditions:

```text
GPS previously had a valid fix
        AND
GPS becomes invalid
        AND
remains invalid for 30 seconds
```

Then:

```text
GNSS_JAMMING_SUSPECTED
```

Rules:

* Device should otherwise be operational.
* No event if GPS was never valid after boot.
* One event per invalid episode.
* GPS recovery re-arms detection.
* Do not claim that jamming is definitely occurring.

---

# 25. NETWORK_DISCONNECTED

Use:

```text
network.connected
```

not RSSI.

Transition:

```text
CONNECTED → DISCONNECTED
```

must remain disconnected for:

```text
5 seconds
```

Then:

```text
NETWORK_DISCONNECTED
```

Rules:

* One event per disconnect episode.
* If connection returns before confirmation, no event.

---

# 26. NETWORK_RECONNECTED

Only after a confirmed network disconnect:

```text
NETWORK_DISCONNECTED
        ↓
network becomes connected
        ↓
connected for 5 seconds
        ↓
NETWORK_RECONNECTED
```

Rules:

* Initial connection during boot is NOT NETWORK_RECONNECTED.
* Reconnection must follow a confirmed disconnect.
* One event per reconnection episode.

---

# 27. Startup / reboot behavior

The system uses:

**New transitions after boot**

At boot, existing states are established silently.

Do NOT generate:

```text
IGNITION_ON
IGNITION_OFF
ENGINE_START
ENGINE_STOP
TRIP_START
TRIP_END
POWER_CUT
NETWORK_RECONNECTED
GNSS_JAMMING_SUSPECTED
```

for conditions that existed before initialization.

Exception:

```text
ENCLOSURE_OPEN
```

is generated if the enclosure is already open at boot.

---

# 28. Startup engine baseline

Do NOT assume:

```cpp
engineRunning = false;
```

at boot.

Otherwise, if the device boots while the engine is already running, the system would generate a false ENGINE_START.

Instead:

```text
BOOT
 ↓
if ignition OFF
    engine = STOPPED

if ignition ON
    use IMU
    ↓
    observe engine vibration
    ↓
    confirm running/stopped
    ↓
    establish engine baseline silently
```

If engine is already running:

```text
engineRunning = true
```

without ENGINE_START.

If engine is stopped:

```text
engineRunning = false
```

without ENGINE_STOP.

---

# 29. Startup trip baseline

After engine baseline:

If engine is stopped:

```text
tripActive = false
```

If engine is running:

```text
GPS valid
AND
speed >= movement threshold
```

may be confirmed for the configured trip-start duration.

If already moving at boot:

```text
tripActive = true
```

without TRIP_START.

If stationary at boot:

```text
tripActive = false
```

Later movement creates a normal TRIP_START.

---

# 30. Event processing order

For each SensorSnapshot:

```text
1. Snapshot validation
2. Ignition
3. External Power
4. Network
5. GPS / GNSS
6. Enclosure
7. Engine
8. Trip
9. Driving events
10. Event Queue
```

Dependencies must be respected.

For example:

```text
ENGINE_STOP
```

must be processed before determining:

```text
TRIP_END
```

because trip state depends on engine state.

Multiple events may be generated from one snapshot.

---

# 31. State independence

Do not build one giant state machine.

Maintain independent state machines for:

```text
Ignition
Engine
Trip
Power
Network
GPS
Enclosure
Harsh acceleration
Harsh braking
Impact
```

They may interact through derived states, but each should have its own transition logic and timers.

---

# 32. Event location

When generating an event, attach the latest available:

```text
latitude
longitude
speed
heading
GPS validity
```

If GPS is invalid, preserve:

```text
valid = false
```

Do not fabricate coordinates.

---

# 33. Event payload

Keep common fields in Event.

Use JSON payload for event-specific information.

Examples:

### POWER_CUT

```json
{
    "vehicle_power_voltage": 0.0,
    "backup_voltage": 3.8
}
```

### HARSH_BRAKING

```json
{
    "acceleration_mps2": -4.2,
    "threshold_mps2": -3.0
}
```

### IMPACT

```json
{
    "dynamic_acceleration_mps2": 45.1,
    "threshold_mps2": 39.2
}
```

---

# 34. Configuration changes

The EventDetector should eventually support:

```cpp
applyConfig(newConfig)
```

When a new configuration is applied:

1. Validate configuration before application.
2. Replace configuration atomically.
3. Reset active confirmation timers.
4. Preserve established state unless explicitly required otherwise.
5. Do not generate artificial events because of configuration changes.

---

# 35. Production considerations

Keep these concerns separate from event detection:

```text
Sensor acquisition
Sensor validation
Event detection
Event persistence
Event retry
MQTT publishing
Cloud acknowledgement
Telemetry
Configuration management
OTA
Logging
Diagnostics
```

EventDetector should not directly publish MQTT messages.

The intended architecture is:

```text
Sensor Drivers
      ↓
Sensor Collector
      ↓
EventDetector
      ↓
EventQueue
      ↓
Event Store / Outbox
      ↓
MQTT Publisher
      ↓
Cloud
```

Events should eventually support reliable delivery and retry.

---

# 36. Current implementation status

Already designed:

* SensorData
* SensorSnapshot
* EventConfig
* DerivedState
* ConditionTimer
* Event
* EventQueue
* EventDetector skeleton
* Startup baseline architecture
* Engine dynamic-acceleration concept

Still to implement carefully:

1. Ignition state machine
2. External power state machine
3. Network state machine
4. GNSS state machine
5. Enclosure state machine
6. Engine normal state machine
7. Trip state machine
8. Harsh acceleration
9. Harsh braking
10. Impact
11. Event ID generation
12. Event location
13. Event payload generation
14. Event queue handling
15. Configuration validation
16. MQTT/outbox integration

---

# 37. Critical implementation rule

Before implementing each event, first explain:

1. Input signals
2. Preconditions
3. Trigger condition
4. Confirmation/debounce
5. State transition
6. Reset condition
7. Duplicate prevention
8. Startup behavior
9. Interaction with other events
10. Edge cases

Then show the code for that event.

Do NOT implement all events in one huge code block.

Start with:

**IGNITION_ON / IGNITION_OFF**

and wait for my instruction before moving to the next event.
