# Kdam library

Easy names for KDAM development boards: `I2C1`, `I2C2`, `SPI1`, `SPI2`,
`UART1` and `Kdam.led()`.

Needs the **KDAM Development** board package (see the main README:
https://github.com/kakada4life/kdam-arduino) and a KDAM board
selected in **Tools → Board → KDAM Development**.

```cpp
#include <Kdam.h>

void setup() {
  I2C1.begin();          // = Wire on SDA / SCL
  SPI1.begin();          // = SPI on MOSI / SCLK / MISO / CS
  UART1.begin(115200);   // = Serial1 on TX1 / RX1
}

void loop() {
  Kdam.ledToggle();
  delay(500);
}
```
