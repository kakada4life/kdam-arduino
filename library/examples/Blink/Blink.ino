/*
  Blink - make the built-in LED flash.

  The LED on a KRAB board is next to the D8 pin.
  Krab.led(true) turns it on, Krab.led(false) turns it off.
*/
#include <Krab.h>

void setup() {
  // Nothing to set up: Krab.led() does it for you.
}

void loop() {
  Krab.led(true);   // LED on
  delay(500);       // wait half a second
  Krab.led(false);  // LED off
  delay(500);
}
