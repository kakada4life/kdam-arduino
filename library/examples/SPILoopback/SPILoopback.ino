/*
  SPILoopback - test SPI1 with just one wire.

  Wiring: connect MOSI to MISO with a jumper wire. Nothing else.

  The board sends bytes out of MOSI and reads them back on MISO.
  Open Tools > Serial Monitor (115200 baud).
  With the wire: "PASS". Without the wire: "FAIL".
*/
#include <Kdam.h>

void setup() {
  Serial.begin(115200);
  SPI1.begin();  // uses the MOSI, SCLK, MISO and CS pins
  pinMode(CS, OUTPUT);
  digitalWrite(CS, HIGH);
}

void loop() {
  uint8_t sent[] = { 0x00, 0x55, 0xAA, 0xFF, 0x12, 0x34 };
  int errors = 0;

  SPI1.beginTransaction(SPISettings(1000000, MSBFIRST, SPI_MODE0));
  digitalWrite(CS, LOW);
  for (uint8_t i = 0; i < sizeof(sent); i++) {
    uint8_t received = SPI1.transfer(sent[i]);
    if (received != sent[i]) {
      errors++;
    }
  }
  digitalWrite(CS, HIGH);
  SPI1.endTransaction();

  if (errors == 0) {
    Serial.println("PASS - every byte came back");
    Kdam.led(true);
  } else {
    Serial.print("FAIL - ");
    Serial.print(errors);
    Serial.println(" byte(s) were wrong. Is MOSI connected to MISO?");
    Kdam.led(false);
  }

  delay(1000);
}
