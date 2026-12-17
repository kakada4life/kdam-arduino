#include "Kdam.h"

// Inside this file we need the real names, not the short-name macros.
#undef SPI2

kdam::Board Kdam;

namespace kdam {

#if KDAM_HAS_SPI2
// The default SPI object uses the FSPI bus, so the second one uses HSPI.
// It has no default pins: give them in SPI2.begin(sclk, miso, mosi, cs).
SPIClass SPI2(HSPI);
#endif

#ifdef KDAM_LED_ON
void Board::led(bool on) {
  if (!_ledReady) {
    pinMode(LED_BUILTIN, OUTPUT);
    _ledReady = true;
  }
  _ledOn = on;
  digitalWrite(LED_BUILTIN, on ? KDAM_LED_ON : KDAM_LED_OFF);
}

void Board::ledToggle() {
  led(!_ledOn);
}
#endif

}  // namespace kdam
