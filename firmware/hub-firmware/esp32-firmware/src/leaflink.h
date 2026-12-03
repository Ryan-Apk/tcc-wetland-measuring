#pragma once

#include <stddef.h>

// Hub <-> leaf nodes on the local radio. LoRa later; whatever stands in now.
// Mostly inbound: leaves push readings, the hub occasionally talks back.
// Separate from uplink.h on purpose - a leaf being unreachable and the
// internet being down are different problems with different retries.

bool leaflinkBegin();

// Next message waiting from any leaf. Non-blocking.
// Copies at most len-1 bytes plus a terminator into buf, and writes the
// sender into nodeId if it is not null.
// Returns bytes written, 0 if nothing waiting, -1 on error.
int leaflinkReceive(char* buf, size_t len, uint8_t* nodeId);

// Returns false on any failure, including an unknown or unreachable node.
bool leaflinkSend(uint8_t nodeId, const char* payload);
