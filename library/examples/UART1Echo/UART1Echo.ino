/*
  UART1Echo - talk to another device on TX1 / RX1.

  Wiring to another serial device (GPS, another board, a USB-serial cable):
    KRAB TX1  ->  other device RX
    KRAB RX1  <-  other device TX
    KRAB GND  --  other device GND
  Quick self-test without another device: connect TX1 to RX1.

  Everything you type in the Serial Monitor (115200 baud) is sent out of TX1.
  Everything that arrives on RX1 is shown in the Serial Monitor.
*/
#include <Krab.h>

void setup() {
  Serial.begin(115200);  // USB, to the computer
  UART1.begin(115200);   // TX1 / RX1
  Serial.println("UART1 echo ready. Type something!");
}

void loop() {
  // computer -> TX1
  while (Serial.available()) {
    UART1.write(Serial.read());
  }

  // RX1 -> computer
  while (UART1.available()) {
    Serial.write(UART1.read());
  }
}
