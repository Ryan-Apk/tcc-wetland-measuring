#pragma once
#include <Arduino.h>
#include "secrets.h"

// Use LOG instead of Serial. DEV_MODE (in secrets.h) 1 = print, 0/unset = silent.
#if defined(DEV_MODE) && DEV_MODE
#define LOG Serial
#else
class NullLog : public Print {
public:
    void begin(unsigned long) {}
    size_t write(uint8_t) override { return 1; }
    size_t write(const uint8_t*, size_t n) override { return n; }
};
inline NullLog nullLog;
#define LOG nullLog
#endif
