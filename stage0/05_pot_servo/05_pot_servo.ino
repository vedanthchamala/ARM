/*
 * 05_pot_servo — Stage 0, Step 6
 *
 * WHAT THIS PROVES: the ENTIRE Stage 1 control pipeline, minus the radio.
 * Sensor -> ADC number -> mapped value -> servo position. When the flex
 * sensors arrive on Aug 3-5, swapping the potentiometer for a flex sensor
 * plus a fixed resistor is a two-wire change. The code barely moves.
 *
 * ------------------------------------------------------------------
 * WIRING — the potentiometer (the little knob from the ELEGOO kit) has
 * three legs. It is a voltage divider you can turn by hand.
 *
 *   Potentiometer OUTER leg 1 -> ESP32 3.3 V     <-- NOT 5 V. See warning.
 *   Potentiometer MIDDLE leg  -> ESP32 GPIO 34   (the ADC input)
 *   Potentiometer OUTER leg 2 -> ground rail
 *
 *   Servo, unchanged from sketch 04:
 *     BROWN  -> ground rail
 *     RED    -> +5 V rail (wall supply)
 *     ORANGE -> GPIO 18
 *
 *   ESP32 GND -> ground rail  (still required, still the common ground)
 * ------------------------------------------------------------------
 *
 * *** TWO WARNINGS THAT WILL COST YOU A BOARD IF IGNORED ***
 *
 * 1. The potentiometer's top leg goes to the ESP32's 3.3 V pin, NOT to the
 *    5 V rail. ESP32 GPIO pins are NOT 5 V tolerant. Putting 5 V into
 *    GPIO 34 can permanently damage the chip. This is the single most
 *    common way beginners kill an ESP32.
 *
 * 2. GPIO 34 is on ADC1. Analog sensors MUST live on ADC1 pins:
 *    GPIO 32, 33, 34, 35, 36, 39. ADC2 pins silently stop working the
 *    moment the WiFi radio turns on, which produces a bug that seems
 *    impossible — the sensor works perfectly until Stage 1's wireless code
 *    runs, then reads garbage forever.
 *
 * PIN ASSIGNMENTS:
 *   GPIO 34 — potentiometer wiper (input only, ADC1)
 *   GPIO 18 — servo signal
 */

#include <ESP32Servo.h>

const int POT_PIN   = 34;
const int SERVO_PIN = 18;

// Same safe pulse band as sketch 04. See the long note there before widening.
const int PULSE_MIN_US = 1000;
const int PULSE_MAX_US = 2000;

const int SERVO_MIN = 15;
const int SERVO_MAX = 165;

// --- ADC calibration ---------------------------------------------------
// The ESP32's ADC does NOT actually span 0-4095 across your knob's travel.
// At the default attenuation it saturates around 3.1 V, so the top of the
// range reads a flat 4095 well before the knob stops turning, and it never
// quite reaches 0 at the bottom. Using the theoretical 0-4095 means part of
// your travel does nothing at all.
//
// SO: run this sketch once, turn the knob slowly to each extreme, watch the
// `raw` column, and put YOUR measured values here. Log them in LOG.md.
// This is exactly the calibration the flex sensor will need, where the
// usable span is much narrower and getting it wrong costs most of your range.
const int ADC_MIN = 0;       // <-- replace with your measured minimum
const int ADC_MAX = 4095;    // <-- replace with your measured maximum

Servo myServo;
unsigned long lastPrint = 0;
int smoothed = 0;            // running average, see below

void setup() {
  Serial.begin(115200);
  delay(1000);
  Serial.println();
  Serial.println("05_pot_servo starting — turn the knob");

  ESP32PWM::allocateTimer(0);
  myServo.setPeriodHertz(50);
  myServo.setTimerWidth(16);   // must come before attach(); see sketch 04
  myServo.attach(SERVO_PIN, PULSE_MIN_US, PULSE_MAX_US);

  smoothed = analogRead(POT_PIN);   // seed the filter with a real reading
}

void loop() {
  int raw = analogRead(POT_PIN);    // 0 to 4095 (12-bit ADC)

  // --- Simple smoothing filter -------------------------------------
  // The raw ADC reading jitters by a few counts even when nothing moves.
  // Fed straight to a servo, that jitter becomes a constant twitch.
  // This blends 80% of the old value with 20% of the new one, which damps
  // noise at the cost of a little lag. This is an "exponential moving
  // average" and it is the same filter you will use on the flex sensor.
  //
  // The "+ 2" is rounding. Without it, integer division truncates toward
  // zero and the filter develops a one-sided dead zone: a rising input only
  // 1-4 counts above `smoothed` produces a change of exactly 0, so it never
  // quite catches up, while a falling input tracks perfectly. Tiny here, but
  // visible in the serial trace and worth understanding before the flex
  // sensor, where the usable span is much narrower.
  smoothed = (smoothed * 4 + raw + 2) / 5;

  // --- Map the sensor range onto the servo range --------------------
  int angle = map(smoothed, ADC_MIN, ADC_MAX, SERVO_MIN, SERVO_MAX);
  angle = constrain(angle, SERVO_MIN, SERVO_MAX);   // never command past limits

  myServo.write(angle);

  // Print 5x a second — fast enough to watch, slow enough to read.
  if (millis() - lastPrint >= 200) {
    lastPrint = millis();
    Serial.print("raw: ");
    Serial.print(raw);
    Serial.print("\tsmoothed: ");
    Serial.print(smoothed);
    Serial.print("\tangle: ");
    Serial.println(angle);
  }

  delay(15);
}
