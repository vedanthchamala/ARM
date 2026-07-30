/*
 * 02_serial_hello — Stage 0, Step 3
 *
 * WHAT THIS PROVES: you have a working two-way debugging channel. From here
 * on, every bug you hit gets diagnosed by printing values to this window.
 * This is the single most important tool in embedded work.
 *
 * WIRING: none. Just the USB cable.
 *
 * HOW TO USE: upload, then open Tools -> Serial Monitor and set the baud
 * dropdown in the bottom-right to 115200. Gibberish characters mean the
 * baud rate is wrong, not that the board is broken.
 *
 * ALSO set the line-ending dropdown (next to the baud dropdown) to
 * "New Line". On "No Line Ending" the board waits for a newline that never
 * arrives, and the echo below stalls until the read times out.
 *
 * TRY THIS: type any text into the Serial Monitor input box and press
 * Enter. The board echoes it back. That proves the channel works in BOTH
 * directions — you can send commands to the arm later this way.
 */

unsigned long counter = 0;
unsigned long lastPrint = 0;

void setup() {
  Serial.begin(115200);
  Serial.setTimeout(50);       // don't let readStringUntil() block for a full
                               // second and stall the counter below
  delay(1000);                 // give the USB connection a moment to settle
  Serial.println();
  Serial.println("=================================");
  Serial.println(" ESP32 alive. Serial channel up.");
  Serial.println(" Type something and press Enter.");
  Serial.println("=================================");
}

void loop() {
  // Print a counter once per second WITHOUT using delay(), so the board
  // stays free to do other things. This "check the clock" pattern is how
  // all real embedded timing works — delay() freezes everything.
  if (millis() - lastPrint >= 1000) {
    lastPrint = millis();
    counter++;
    Serial.print("uptime: ");
    Serial.print(counter);
    Serial.println(" s");
  }

  // Echo anything you type back to you.
  if (Serial.available() > 0) {
    String incoming = Serial.readStringUntil('\n');
    incoming.trim();
    if (incoming.length() > 0) {
      Serial.print("  you said: \"");
      Serial.print(incoming);
      Serial.println("\"");
    }
  }
}
