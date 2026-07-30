/*
 * 07_pca9685_two_servos — Stage 0, Step 8.  STAGE 0 COMPLETE.
 *
 * WHAT THIS PROVES: the real arm-side power architecture. From here on,
 * every servo on the arm is driven by the PCA9685, and servo current never
 * touches the ESP32.
 *
 * ------------------------------------------------------------------
 * WIRING
 *
 *   ESP32 -> PCA9685 (logic side):
 *     3.3 V   -> VCC
 *     GND     -> GND
 *     GPIO 21 -> SDA
 *     GPIO 22 -> SCL
 *
 *   5 V wall supply -> PCA9685 (power side):
 *     + -> V+ screw terminal      <-- CHECK POLARITY WITH THE MULTIMETER
 *     - -> GND screw terminal         BEFORE PLUGGING IN. Reversed = dead board.
 *
 *   Servos plug into channel headers 0 and 1. The 3-pin headers are keyed:
 *     brown/black wire goes to the GND row (the row nearest the board edge,
 *     usually marked with a "-" or "GND" silkscreen).
 *
 *   *** GET THIS BACKWARDS AND YOU DESTROY THE CHANNEL. *** Reversing the
 *   plug swaps ground and signal (V+ stays in the middle), so the servo's
 *   entire motor return current — hundreds of mA — tries to flow through the
 *   PCA9685's signal pin, which is rated for about 25 mA. Read the silkscreen
 *   before every single plug-in.
 *
 *   A 470-1000 uF capacitor across V+ and GND, close to the board, absorbs
 *   the current spikes servos create when they start moving. The stripe on
 *   the capacitor marks the NEGATIVE leg. Backwards electrolytic capacitors
 *   burst. Check twice.
 * ------------------------------------------------------------------
 *
 * SERVO PULSE CALIBRATION: the PCA9685 library speaks in raw "ticks", not
 * degrees. SERVO_MIN_TICKS / SERVO_MAX_TICKS below are typical values, but
 * every servo differs. Widen them slowly, watching the servo. The moment it
 * buzzes at the end of travel, you have gone too far — back off.
 *
 * NEVER let a servo sit buzzing. It is stalled, heating up, and on its way to
 * failing. An SG90 stalls at roughly 0.7 A; an MG996R approaches 2.5 A, which
 * is why four of them stalling at once would swamp the 5 A supply.
 */

#include <Wire.h>
#include <Adafruit_PWMServoDriver.h>

Adafruit_PWMServoDriver pwm = Adafruit_PWMServoDriver(0x40);

const int SERVO_FREQ_HZ   = 50;   // hobby servos: 50 Hz = one pulse per 20 ms

// Pulse length in ticks, out of 4096 per 20 ms cycle.
// 205 ticks is about 1.0 ms, 410 ticks is about 2.0 ms — the standard, safe
// hobby servo band. These deliberately do NOT use the servo's full travel.
// Widen them 20 ticks at a time, watching the servo, and stop the moment you
// hear buzzing at the end of a sweep. That is the mechanical limit.
const int SERVO_MIN_TICKS = 205;
const int SERVO_MAX_TICKS = 410;

const int CH_A = 0;   // first servo, PCA9685 channel 0
const int CH_B = 1;   // second servo, PCA9685 channel 1

// Convert a human angle (0-180) into PCA9685 ticks.
int angleToTicks(int angle) {
  angle = constrain(angle, 0, 180);
  return map(angle, 0, 180, SERVO_MIN_TICKS, SERVO_MAX_TICKS);
}

void setup() {
  Serial.begin(115200);
  delay(1000);
  Serial.println();
  Serial.println("07_pca9685_two_servos starting");

  Wire.begin(21, 22);

  if (!pwm.begin()) {
    Serial.println("!! PCA9685 did not respond.");
    Serial.println("!! This is wiring or power, not code.");
    Serial.println("!! Go back and run 06_i2c_scanner.");
  }

  // 27 MHz, NOT the datasheet's 25 MHz. Adafruit measured the real oscillator
  // on these boards and 27 MHz gives accurate pulse widths. If your servos
  // land consistently off-centre, this is the number to trim.
  pwm.setOscillatorFrequency(27000000);
  pwm.setPWMFreq(SERVO_FREQ_HZ);
  delay(10);

  // Park both servos centred before doing anything else.
  pwm.setPWM(CH_A, 0, angleToTicks(90));
  pwm.setPWM(CH_B, 0, angleToTicks(90));
  Serial.println("both centred at 90 — pausing 2 s");
  delay(2000);
}

void loop() {
  // Move both at once, in opposite directions, so you can see that
  // simultaneous multi-servo control actually works. This is the thing a
  // single ESP32 struggles to do cleanly and the PCA9685 does for free.
  for (int angle = 30; angle <= 150; angle++) {
    pwm.setPWM(CH_A, 0, angleToTicks(angle));
    pwm.setPWM(CH_B, 0, angleToTicks(180 - angle));
    delay(15);
  }
  Serial.println("A at 150, B at 30");
  delay(500);

  for (int angle = 150; angle >= 30; angle--) {
    pwm.setPWM(CH_A, 0, angleToTicks(angle));
    pwm.setPWM(CH_B, 0, angleToTicks(180 - angle));
    delay(15);
  }
  Serial.println("A at 30, B at 150");
  delay(500);
}
