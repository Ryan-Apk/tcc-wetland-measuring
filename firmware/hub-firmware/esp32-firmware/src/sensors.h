#pragma once

// Every read returns NAN if that sensor is missing or the read failed, so
// callers check with isnan() and never see a plausible-looking fake number.

bool sensorsBegin();

float readAirTemp();        // degrees C      (AHT20)
float readWaterTemp();      // degrees C      (probe, not wired yet)
float readLux();            // lux            (BH1750)
float readBaroPressure();   // hPa            (BMP280)
float readHumidity();       // % relative     (AHT20)
