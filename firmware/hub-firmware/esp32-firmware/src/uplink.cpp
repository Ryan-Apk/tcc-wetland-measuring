#include <Arduino.h>
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include "uplink.h"
#include "secrets.h"

// Credentials live in secrets.h (gitignored). See secrets-example.h.
static const char *ssid = WIFI_SSID;
static const char *password = WIFI_PASSWORD;

static const unsigned long UPLINK_CONNECT_TIMEOUT_MS = 20000;

// TODO make this connect via cell module to the cell network
bool uplinkBegin() {
    Serial.println();
    Serial.println("******************************************************");
    Serial.print("Connecting to ");
    Serial.println(ssid);

    WiFi.mode(WIFI_STA);
    WiFi.disconnect();
    // the below is for debugging, it prints all the wifi networks nearby
    // int n = WiFi.scanNetworks();
    // for (int i = 0; i < n; i++) {
    //     Serial.printf("%-24s ch%-3d %4d dBm  enc=%d\n",
    //         WiFi.SSID(i).c_str(), WiFi.channel(i), WiFi.RSSI(i), WiFi.encryptionType(i));
    // }

    WiFi.begin(ssid, password);

    // Must give up: a hub that blocks here forever stops collecting from the
    // leaf nodes too, and a wetland site has no one around to reboot it.
    unsigned long start = millis();
    while (WiFi.status() != WL_CONNECTED) {
        if (millis() - start > UPLINK_CONNECT_TIMEOUT_MS) {
            Serial.print("\nWiFi failed, status=");
            Serial.println(WiFi.status());   // 1=no SSID found, 4=connect failed, 6=disconnected
            return false;
        }
        delay(500);
        Serial.print(".");
    }

    Serial.println("");
    Serial.println("WiFi connected");
    Serial.print("IP address: ");
    Serial.println(WiFi.localIP());
    Serial.print("my MAC: ");
    Serial.println(WiFi.macAddress());
    return true;
}

// payload must be a JSON object/array; endpoint is a full URL (ip+port or dns).
// TODO strip this of its logging, this is a helper func and shouldnt be logging
int uplinkSend(const JsonDocument& payload, const char* endpoint) {
    if (endpoint == nullptr) return -1;
    if (!uplinkConnected()) return -2;

    String jsonPayload;
    serializeJson(payload, jsonPayload);   // writes into the String, returns a byte count

    Serial.print("[uplink] sending: ");
    Serial.print(jsonPayload);
    Serial.print(" to ");
    Serial.println(endpoint);

    // shortcut: setInsecure() skips TLS certificate checks, so this traffic can
    // be intercepted. Before any real deployment, pin the CA cert with
    // client.setCACert(). Fine on a trusted LAN during development only.
    WiFiClientSecure client;
    client.setInsecure();

    HTTPClient http;
    if (!http.begin(client, endpoint)) return -3;
    http.addHeader("Content-Type", "application/json");

    int httpResponseCode = http.POST(jsonPayload);

    if (httpResponseCode > 0) {
        Serial.print("[uplink] HTTP Response code: ");
        Serial.println(httpResponseCode);
        Serial.println(http.getString());
    } else {
        Serial.print("[uplink] Error code: ");
        Serial.println(httpResponseCode);
    }

    http.end(); // Free resources

    return httpResponseCode;
}

int uplinkPoll(char *buf, size_t len) {
    if (buf == nullptr || len == 0) return -1;
    buf[0] = '\0';
    return 0;
}

bool uplinkConnected() {
    return WiFi.status() == WL_CONNECTED;
}
