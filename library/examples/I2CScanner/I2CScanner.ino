/*
  I2CScanner - find the I2C devices plugged into I2C1.

  Wiring: connect your sensor's SDA to SDA, SCL to SCL,
  VCC to 3V3 and GND to GND.

  Open Tools > Serial Monitor (115200 baud). Every 5 seconds the
  sketch prints the address of every device it finds, for example 0x3C.
*/
#include <Krab.h>

void setup() {
  Serial.begin(115200);
  I2C1.begin();  // uses the SDA and SCL pins
}

void loop() {
  Serial.println("Scanning I2C1 ...");
  int found = 0;

  for (uint8_t address = 1; address < 127; address++) {
    I2C1.beginTransmission(address);
    if (I2C1.endTransmission() == 0) {
      Serial.print("  Found a device at 0x");
      if (address < 16) {
        Serial.print("0");
      }
      Serial.println(address, HEX);
      found++;
    }
  }

  if (found == 0) {
    Serial.println("  No devices found. Check the wires!");
  } else {
    Serial.print("  Done, found ");
    Serial.print(found);
    Serial.println(" device(s).");
  }

  delay(5000);
}
