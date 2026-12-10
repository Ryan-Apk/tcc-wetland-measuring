#pragma once

// Template. Copy to secrets.h and fill in. secrets.h is gitignored.
//   cp src/secrets-example.h src/secrets.h

constexpr const char* WIFI_SSID     = "your-ssid";
constexpr const char* WIFI_PASSWORD = "your-password";

constexpr const char* UPLINK_URL    = "https://example.workers.dev/readings";
constexpr const char* DEVICE_ID     = "hub-01";

#define DEV_MODE 1   // 1 = print to Serial, 0 = silent
