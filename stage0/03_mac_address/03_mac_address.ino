/*
 * 03_mac_address — Stage 0, housekeeping
 *
 * WHAT THIS IS FOR: ESP-NOW (the wireless protocol in Stage 1) sends packets
 * to a specific board by its MAC address — a permanent 6-byte serial number
 * burned into every WiFi chip. The glove board needs to know the arm board's
 * address before it can talk to it.
 *
 * WIRING: none.
 *
 * WHAT TO DO: run this on EACH ESP32 in turn. Write both addresses into the
 * measurements table in LOG.md. Also put a piece of tape on each board
 * labelling it #1 / #2 so you never confuse them again.
 *
 * The address looks like:  A0:B7:65:2C:1D:E4
 */

#include <WiFi.h>

void setup() {
  Serial.begin(115200);
  delay(1000);

  // The MAC address only reads correctly once the WiFi radio is initialised.
  WiFi.mode(WIFI_STA);

  Serial.println();
  Serial.println("=================================");
  Serial.print(" This board's MAC address: ");
  Serial.println(WiFi.macAddress());
  Serial.println(" Write it in LOG.md, then label");
  Serial.println(" the board with tape.");
  Serial.println("=================================");
}

void loop() {
  // Reprint every 5 s so you can plug in, open the monitor late, and still
  // catch it without hitting reset.
  delay(5000);
  Serial.print("MAC: ");
  Serial.println(WiFi.macAddress());
}
