#pragma once

#include <time.h>

// Unix epoch seconds, UTC, everywhere. Local time and formatting are a
// display concern - do them at the far end, not on the hub.

bool rtcBegin();

// 0 if the clock has never been set or the chip is unreachable.
time_t rtcNow();

bool rtcSet(time_t epoch);

// False after a power loss with a dead backup cell: timestamps are garbage,
// so the caller should resync before trusting anything it logs.
bool rtcValid();
