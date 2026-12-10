#include <Arduino.h>
#include "debug_log.h"
#include <math.h>
#include "sensors.h"

// shortcut: stubs only. Move the aht/bmp/BH1750 objects out of
// esp32-firmware.ino into statics here so the sketch never touches a driver.

bool sensorsBegin() {
    LOG.println("sensors: begin (stub)");
    return true;
}

float readAirTemp()      { return NAN; }
float readWaterTemp()    { return NAN; }
float readLux()          { return NAN; }
float readBaroPressure() { return NAN; }
float readHumidity()     { return NAN; }
