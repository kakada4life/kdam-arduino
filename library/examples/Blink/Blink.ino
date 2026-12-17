/*
  Blink - make the built-in LED flash.

  The LED on a KDAM board is next to the D8 pin.
  Kdam.led(true) turns it on, Kdam.led(false) turns it off.
*/
#include <Kdam.h>

void setup() {
  // Nothing to set up: Kdam.led() does it for you.
}

void loop() {
  Kdam.led(true);   // LED on
  delay(500);       // wait half a second
  Kdam.led(false);  // LED off
  delay(500);
}
