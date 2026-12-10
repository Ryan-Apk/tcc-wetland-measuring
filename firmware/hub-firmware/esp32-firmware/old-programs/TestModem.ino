#define TINY_GSM_MODEM_SIM7080
#define TINY_GSM_DEBUG Serial   // prints debug info
#include <TinyGsmClient.h>

TinyGsm modem(Serial1);

void setup() {
    Serial.begin(115200);
    Serial1.begin(115200, SERIAL_8N1, 44, 43); // RX=D7, TX=D6
    delay(3000);

    modem.restart();
    Serial.println(modem.getModemInfo());
    Serial.print("SIM status: "); Serial.println(modem.getSimStatus());
    Serial.print("Signal: ");     Serial.println(modem.getSignalQuality());

    if (modem.waitForNetwork(60000L)) {
        Serial.println("Registered");
        modem.gprsConnect("your-apn");   // APN from your SIM provider
        Serial.println(modem.localIP());
    } else {
        Serial.println("No network");
    }
}

void loop() {}