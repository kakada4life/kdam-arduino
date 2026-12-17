/*
  AnalogRead - read a voltage on pin A0.

  Wiring: connect the middle leg of a potentiometer to A0,
  one outer leg to 3V3 and the other outer leg to GND.

  Open Tools > Serial Monitor (115200 baud) and turn the knob.
  You will see a number from 0 to 4095, and the voltage in millivolts.
*/
#include <Kdam.h>

void setup() {
  Serial.begin(115200);
}

void loop() {
  int value = analogRead(A0);              // 0 ... 4095
  int millivolts = analogReadMilliVolts(A0);

  Serial.print("A0 = ");
  Serial.print(value);
  Serial.print("   (");
  Serial.print(millivolts);
  Serial.println(" mV)");

  delay(200);
}
