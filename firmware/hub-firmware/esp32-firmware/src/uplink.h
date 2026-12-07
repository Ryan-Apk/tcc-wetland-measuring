#pragma once

#include <stddef.h>
#include <ArduinoJson.h>

// Hub -> wider internet. WiFi + HTTP today; no WiFi/HTTP types leak through
// this header, or swapping the backend means touching every caller.
// Mostly outbound: readings up, the occasional config or command back down.

// Returns false if it could not join within UPLINK_CONNECT_TIMEOUT_MS.
bool uplinkBegin();

// Returns the HTTP status code, or a negative number on failure.
int uplinkSend(const JsonDocument& payload, const char* endpoint);

// Non-blocking check for anything the server sent back (config, commands).
// Copies at most len-1 bytes plus a terminator into buf.
// Returns bytes written, 0 if nothing waiting, -1 on error.
int uplinkPoll(char* buf, size_t len);

bool uplinkConnected();
