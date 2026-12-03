#include <Arduino.h>
#include "leaflink.h"

// shortcut: every function is a stub. A radio packet is untrusted input -
// validate length and sender here before anything downstream sees it.

bool leaflinkBegin() {
    Serial.println("leaflink: begin (stub)");
    return true;
}

int leaflinkReceive(char* buf, size_t len, uint8_t* nodeId) {
    if (buf == nullptr || len == 0) return -1;
    buf[0] = '\0';
    if (nodeId != nullptr) *nodeId = 0;
    return 0;
}

bool leaflinkSend(uint8_t nodeId, const char* payload) {
    if (payload == nullptr) return false;
    Serial.print("leaflink: send (stub) to node ");
    Serial.print(nodeId);
    Serial.print(" ");
    Serial.println(payload);
    return true;
}
