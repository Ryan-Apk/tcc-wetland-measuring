#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_AHTX0.h>
#include <Adafruit_BMP280.h>
#include <hp_BH1750.h>
#include "src/uplink.h"
#include "src/leaflink.h"
#include "src/sensors.h"
#include "src/rtc.h"
// quotes = file in this sketch folder, angle brackets = installed library
// make sure these libraries are installed before doing anything aye

Adafruit_AHTX0 aht;      //AHT20 humidity + temperature, address 0x38
Adafruit_BMP280 bmp;     //BMP280 pressure sensor, address 0x77 or 0x76
hp_BH1750 BH1750; // bh1750 lux sensor, address is 0x23, or 0x5c with address pin, docs say 9600 baud but

const int SDA_PIN = D4;
const int SCL_PIN = D5;

void setup() {
    unsigned long startTime = micros();
    Serial.begin(115200);
    Wire.begin(SDA_PIN, SCL_PIN);           //start I2C on the pins from the table
    Serial.println("OK");
    bool avail = BH1750.begin(BH1750_TO_GROUND); // lux sensor

    if (!aht.begin(&Wire)) {                        //AHT20 uses the default address 0x38
        Serial.println("AHT20 not found - check wiring");
        while (true) delay(10);
    }
    if (!bmp.begin(0x77) && !bmp.begin(0x76)) {  //try both BMP280 addresses
        Serial.println("BMP280 not found - check wiring");
        while (true) delay(10);
    }

    if (!avail) {
        Serial.println("No BH1750 sensor found!");
        while (true) {};
    }

    Serial.println("AHT20 and BMP280 found");

    // connect to uplink to check connection
    uplinkBegin();


    unsigned long endTime = micros();
    unsigned long duration = endTime - startTime;
    Serial.print("Setup done in (us): ");
    Serial.println(duration );
}

void loop() {
    Serial.print("Uplink status: ");
    Serial.println( (uplinkConnected() == true)? "connected" : "disconnected" );
    sensors_event_t humidity, temp;
    aht.getEvent(&humidity, &temp);
    Serial.print(humidity.relative_humidity);
    Serial.println(" humidity");
    Serial.print(temp.temperature);
    Serial.println(" Temperature");
    Serial.print(bmp.readPressure()  / 100.0);
    Serial.println(" Pressure");
    BH1750.start();
    float lux = BH1750.getLux();
    Serial.print(lux);
    Serial.println(" lux");
    Serial.println("--------------");
    delay(2000);
}
