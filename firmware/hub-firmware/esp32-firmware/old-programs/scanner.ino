// #include <Wire.h>

// void setup() {
//   Serial.begin(115200);
//   delay(2000);
//   Wire.begin(5, 6);
// }

// void loop() {
//   int found = 0;
//   for (byte addr = 1; addr < 127; addr++) {
//     Wire.beginTransmission(addr);
//     if (Wire.endTransmission() == 0) {
//       Serial.printf("Found 0x%02X\n", addr);
//       found++;
//     }
//   }
//   if (found == 0) Serial.println("Nothing found");
//   delay(3000);
// }