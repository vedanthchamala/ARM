/*
 * 01_blink — Stage 0, Step 2
 *
 * WHAT THIS PROVES: your USB cable carries data, the CP210x driver works,
 * the Arduino toolchain can compile for ESP32, and the board accepts uploads.
 * If this fails, NOTHING else in the project can work. Do not move on.
 *
 * WIRING: none. Just the USB cable.
 *
 * PIN ASSIGNMENTS:
 *   GPIO 2 — the small blue LED soldered onto most ESP32 dev boards
 *
 * NOTE: a few ESP32 boards wire the onboard LED to a different pin, or have
 * no user LED at all. If you see nothing blinking but the Serial Monitor
 * (115200 baud) prints "tick", the code IS running — your board just has the
 * LED somewhere else. That still counts as a pass.
 */

const int LED_PIN = 2;

void setup() {
  Serial.begin(115200);        // open the debug channel
  pinMode(LED_PIN, OUTPUT);    // tell the chip this pin drives something
  delay(1000);
  Serial.println();
  Serial.println("01_blink starting");
}

void loop() {
  digitalWrite(LED_PIN, HIGH); // LED on
  Serial.println("tick — LED on");
  delay(500);                  // wait half a second

  digitalWrite(LED_PIN, LOW);  // LED off
  Serial.println("tock — LED off");
  delay(500);
}
