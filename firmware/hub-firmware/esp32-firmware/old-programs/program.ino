// // Wiring (ESP32): VDD->3V3, GND->GND, SCL->GPIO22, SDA->GPIO21
// // Libraries: "Adafruit AHTX0" and "Adafruit BMP280 Library" (install dependencies when asked)
// #include <Wire.h>
// #include <Adafruit_AHTX0.h>
// #include <Adafruit_BMP280.h>

// Adafruit_AHTX0 aht;     // AHT20 humidity + temperature, address 0x38
// Adafruit_BMP280 bmp;    // BMP280 pressure sensor, address 0x77 or 0x76

// const int SDA_PIN = D4;  // you can change this
// const int SCL_PIN = D5;  // you can change this

// void setup() {
//   Serial.begin(115200);
//   Wire.begin(SDA_PIN, SCL_PIN);          // start I2C on the pins from the table
//   Serial.println("OK - epartners.co.nz test");

//   if (!aht.begin(&Wire)) {                       // AHT20 uses the default address 0x38
//     Serial.println("AHT20 not found - check wiring");
//     while (true) delay(10);
//   }
//   if (!bmp.begin(0x77) && !bmp.begin(0x76)) { // try both BMP280 addresses
//     Serial.println("BMP280 not found - check wiring");
//     while (true) delay(10);
//   }
//   Serial.println("AHT20 and BMP280 found");
// }

// void loop() {
//   sensors_event_t humidity, temp;
//   aht.getEvent(&humidity, &temp);           // read humidity and temperature

//   Serial.print("Humidity: ");
//   Serial.print(humidity.relative_humidity);
//   Serial.print(" %  Temperature: ");
//   Serial.print(temp.temperature);
//   Serial.print(" C  Pressure: ");
//   Serial.print(bmp.readPressure() / 100.0); // Pa -> hPa
//   Serial.println(" hPa");

//   delay(2000);                              // you can change this (keep it at 2 s or more)
// }
