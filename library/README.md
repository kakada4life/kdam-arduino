# Krab library

Easy names for KRAB development boards: `I2C1`, `I2C2`, `SPI1`, `SPI2`,
`UART1` and `Krab.led()`.

Needs the **KRAB Development** board package (see the main README:
https://github.com/kakada4life/krab-arduino) and a KRAB board
selected in **Tools → Board → KRAB Development**.

```cpp
#include <Krab.h>

void setup() {
  I2C1.begin();          // = Wire on SDA / SCL
  SPI1.begin();          // = SPI on MOSI / SCLK / MISO / CS
  UART1.begin(115200);   // = Serial1 on TX1 / RX1
}

void loop() {
  Krab.ledToggle();
  delay(500);
}
```
