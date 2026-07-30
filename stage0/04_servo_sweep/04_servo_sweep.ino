/*
 * 04_servo_sweep — Stage 0, Step 5.  THE "IT'S ALIVE" MOMENT.
 *
 * WHAT THIS PROVES: PWM signalling works, your power architecture is right,
 * and your grounds are tied together. Three of the four things that break
 * beginners, all at once.
 *
 * ------------------------------------------------------------------
 * WIRING — read every line before you plug anything in.
 *
 *   SG90 servo has three wires:
 *     BROWN  -> ground rail on the breadboard
 *     RED    -> +5 V rail on the breadboard (from the WALL SUPPLY)
 *     ORANGE -> ESP32 GPIO 18   (signal)
 *
 *   5 V wall supply, via its screw-terminal adapter:
 *     + terminal -> breadboard +5 V rail
 *     - terminal -> breadboard ground rail
 *
 *   ESP32:
 *     GND pin -> breadboard ground rail      <-- THE COMMON GROUND WIRE.
 *                                                Without it nothing works
 *                                                and everything looks fine.
 *     GPIO 18 -> servo orange wire
 *
 *   The ESP32 is powered by USB from your laptop. The servo is powered by
 *   the wall supply. They are two separate power systems that must SHARE A
 *   GROUND so they agree on what "0 volts" means.
 *
 *   NEVER connect the servo's RED wire to an ESP32 pin.
 * ------------------------------------------------------------------
 *
 * PIN ASSIGNMENTS:
 *   GPIO 18 — servo signal
 *
 * SAFETY: if the servo buzzes, grinds, or gets warm, CUT POWER IMMEDIATELY.
 * That means it is being commanded past its mechanical limit and it is
 * cooking itself. Narrow PULSE_MIN_US / PULSE_MAX_US below — those, not the
 * degree values, are what actually set how far the servo tries to go.
 */

#include <ESP32Servo.h>

const int SERVO_PIN = 18;

// Pulse width limits in microseconds. 1000-2000 us is the standard, safe
// hobby servo band and is where you START. The library will happily accept
// 500-2400, but that is WIDER than most SG90 clones can physically travel,
// which is how you get the buzzing described above.
//
// The degree limits below do NOT protect you — they are mapped onto whatever
// pulse range you set here. Widen this range, not the degrees, and only
// after watching the servo reach both ends silently.
const int PULSE_MIN_US = 1000;
const int PULSE_MAX_US = 2000;

const int SWEEP_MIN = 10;
const int SWEEP_MAX = 170;

Servo myServo;

void setup() {
  Serial.begin(115200);
  delay(1000);
  Serial.println();
  Serial.println("04_servo_sweep starting");

  // ESP32Servo hands out 4 PWM timer slots (0-3). Reserve one.
  ESP32PWM::allocateTimer(0);

  myServo.setPeriodHertz(50);   // hobby servos want a pulse every 20 ms

  // Resolution. The library defaults to 10-bit, which at 50 Hz means only
  // ~1024 steps per 20 ms cycle = about 1.85 degrees per step — so a
  // one-degree loop would move in visible jerks. 16-bit makes it smooth.
  // MUST be called before attach(), which reads this value.
  myServo.setTimerWidth(16);

  myServo.attach(SERVO_PIN, PULSE_MIN_US, PULSE_MAX_US);

  myServo.write(90);                     // start centred
  Serial.println("centred at 90 deg — pausing 2 s");
  delay(2000);
}

void loop() {
  // Sweep one way, one degree at a time.
  for (int angle = SWEEP_MIN; angle <= SWEEP_MAX; angle++) {
    myServo.write(angle);
    delay(15);                  // 15 ms per degree — slow enough to keep up
  }
  Serial.print("reached ");
  Serial.println(SWEEP_MAX);
  delay(500);

  // And back.
  for (int angle = SWEEP_MAX; angle >= SWEEP_MIN; angle--) {
    myServo.write(angle);
    delay(15);
  }
  Serial.print("reached ");
  Serial.println(SWEEP_MIN);
  delay(500);
}
