### Build Native
```
pio run -e native
```

### Build esp32dev
```
pio run esp32dev
```

### Run Native
```
.pio/build/native/program
```
### Events:
    IGNITION_ON
    IGNITION_OFF
    ENGINE_START
    ENGINE_STOP
    VEHICLE_MOVING
    VEHICLE_STOP
    OVERSPEED
    OVERSPEED_CLEARED
    HARSH_ACCELERATION
    HARSH_BRAKING
    IMPACT
    DEVICE_POWER_TEMPERRED
    DEVICE_ENCLOSURE_TAMPERRED
    DEVICE_GPS_TAMPERRED