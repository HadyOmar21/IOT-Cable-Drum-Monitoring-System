#ifndef GPS_H
#define GPS_H

#include <Arduino.h>
#include <TinyGPS++.h>
#include <SoftwareSerial.h>

void GPS_init(uint8_t rxPin, uint8_t txPin, uint32_t baud);
void GPS_update();
bool GPS_hasFix();
double GPS_getLatitude();
double GPS_getLongitude();
uint8_t GPS_getSatellites();

#endif