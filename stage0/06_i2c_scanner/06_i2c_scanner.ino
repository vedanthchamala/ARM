/*
 * 06_i2c_scanner — Stage 0, Step 7
 *
 * WHAT THIS IS: the most valuable debugging tool in the whole project.
 * It shouts down the two I2C wires asking "is anyone at address 0x01?
 * 0x02? 0x03?..." all the way to 0x7E, and prints whoever answers.
 * (0x00 and 0x7F are reserved by the I2C standard, so they are skipped.)
 *
 * WHY IT MATTERS: when a chip doesn't work, this tells you INSTANTLY
 * whether the problem is wiring/power (device doesn't appear) or your code
 * (device appears but behaves wrong). That split saves hours.
 *
 * ------------------------------------------------------------------
 * WIRING — for the PCA9685 servo driver board:
 *
 *   PCA9685 VCC -> ESP32 3.3 V     (logic power — the chip's brain)
 *   PCA9685 GND -> ground rail
 *   PCA9685 SDA -> ESP32 GPIO 21   (data)
 *   PCA9685 SCL -> ESP32 GPIO 22   (clock)
 *
 *   Do NOT connect the 5 V wall supply to the V+ screw terminal yet.
 *   Get the chip talking first, with no servo power anywhere near it.
 * ------------------------------------------------------------------
 *
 * WHAT YOU WANT TO SEE:
 *   PCA9685 servo driver -> 0x40
 *   MPU6050 IMU          -> 0x68   (Stage 2, not needed yet)
 *
 * IF NOTHING IS FOUND, in order of likelihood:
 *   1. SDA and SCL swapped
 *   2. VCC or GND not actually connected
 *   3. A jumper wire that looks fine but is broken inside — test it with
 *      the multimeter on continuity (it beeps when the wire is good)
 *   4. Headers not soldered well enough to conduct
 */

#include <Wire.h>

const int I2C_SDA = 21;
const int I2C_SCL = 22;

void setup() {
  Serial.begin(115200);
  delay(1000);
  Wire.begin(I2C_SDA, I2C_SCL);
  Serial.println();
  Serial.println("06_i2c_scanner starting");
}

void loop() {
  int found = 0;

  Serial.println("--- scanning 0x01 to 0x7E ---");

  for (byte address = 1; address < 127; address++) {
    Wire.beginTransmission(address);
    byte error = Wire.endTransmission();

    if (error == 0) {
      Serial.print("  device found at 0x");
      if (address < 16) Serial.print("0");
      Serial.print(address, HEX);

      if (address == 0x40) Serial.print("   <- PCA9685 servo driver");
      if (address == 0x68) Serial.print("   <- MPU6050 IMU");
      Serial.println();
      found++;
    }
  }

  if (found == 0) {
    Serial.println("  NOTHING FOUND. This is a wiring or power problem,");
    Serial.println("  not a code problem. Check SDA/SCL, VCC, GND.");
  } else {
    Serial.print("  total devices: ");
    Serial.println(found);
  }

  Serial.println();
  delay(5000);
}
