#include "gps.h"

static TinyGPSPlus gps;
static SoftwareSerial gpsSerial(4, 3);

void GPS_init(uint8_t rxPin, uint8_t txPin, uint32_t baud) {
    gpsSerial.begin(baud);
}

void GPS_update() {
    unsigned long start = millis();

    while (millis() - start < 5) {  // read for ~5ms
        while (gpsSerial.available()) {
            gps.encode(gpsSerial.read());
        }
    }
}

bool GPS_hasFix() {
    return gps.location.isValid();
}

double GPS_getLatitude() {
    return GPS_hasFix() ? gps.location.lat() : 0.0;
}

double GPS_getLongitude() {
    return GPS_hasFix() ? gps.location.lng() : 0.0;
}

uint8_t GPS_getSatellites() {
    if (gps.satellites.isValid())
        return gps.satellites.value();
    else
        return 0;
}