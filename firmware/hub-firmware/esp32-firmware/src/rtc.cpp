#include <Arduino.h>
#include "debug_log.h"
#include "rtc.h"

// shortcut: stubs only. Back this with a DS3231 on the existing I2C bus;
// sync from NTP via comms when the network is up, then trust the chip offline.

bool rtcBegin() {
    LOG.println("rtc: begin (stub)");
    return true;
}

time_t rtcNow() {
    return 0;
}

bool rtcSet(time_t epoch) {
    if (epoch <= 0) return false;
    return true;
}

bool rtcValid() {
    return false;
}
