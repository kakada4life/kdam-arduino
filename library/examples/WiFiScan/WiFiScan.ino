/*
  WiFiScan - list the Wi-Fi networks around you.

  No wiring needed. Open Tools > Serial Monitor (115200 baud).
  The LED is on while the board is scanning.
*/
#include <Krab.h>
#include <WiFi.h>

void setup() {
  Serial.begin(115200);
  WiFi.mode(WIFI_STA);  // be a normal Wi-Fi device
  WiFi.disconnect();
  delay(100);
}

void loop() {
  Serial.println("Scanning ...");
  Krab.led(true);
  int count = WiFi.scanNetworks();
  Krab.led(false);

  if (count == 0) {
    Serial.println("No networks found.");
  } else {
    Serial.print(count);
    Serial.println(" networks found:");
    for (int i = 0; i < count; i++) {
      Serial.print("  ");
      Serial.print(i + 1);
      Serial.print(": ");
      Serial.print(WiFi.SSID(i));
      Serial.print("  (signal ");
      Serial.print(WiFi.RSSI(i));
      Serial.print(" dBm)");
      Serial.println(WiFi.encryptionType(i) == WIFI_AUTH_OPEN ? "  open" : "  locked");
    }
  }
  WiFi.scanDelete();

  Serial.println();
  delay(5000);
}
