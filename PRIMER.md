# Technical Primer

Everything needed to understand the system: architecture, what each part does, the electrical concepts the project rests on, the arrival-day procedure, and a debugging table.

---

## 1. The system, top down

The project is **two independent computers talking over radio**. This framing is the most useful mental model, because almost every bug is answerable with "which side is wrong — glove or arm?"

```
┌─────────── GLOVE SIDE (on your hand) ───────────┐
│                                                  │
│  Flex sensor ──┐                                 │
│                ├──> ESP32 #1 ──> ESP-NOW radio   │
│  MPU6050 IMU ──┘     (reads,        (~1-4 ms)    │
│                       filters,                   │
│                       packages)                  │
│  Power: USB power bank                           │
└──────────────────────────┬───────────────────────┘
                           │  small packet, ~20 bytes
                           │  {claw: 0-100, elbow: deg, ...}
                           ▼
┌─────────── ARM SIDE (on your desk) ─────────────┐
│                                                  │
│  ESP32 #2 ──I2C──> PCA9685 ──PWM──> servos       │
│  (receives,                          (claw,      │
│   maps to                             elbow,     │
│   angles,                             shoulder,  │
│   smooths)                            base)      │
│                                                  │
│  Power: 5V 5A supply ──> PCA9685 V+ rail         │
│         (servos only — never through the ESP32)  │
└──────────────────────────────────────────────────┘
```

**Signal chain end to end:** finger bends → flex sensor resistance rises → voltage divider turns that into a voltage → the ESP32's ADC turns that voltage into a number 0–4095 → code maps it to a claw position 0–100 → packet flies over ESP-NOW → receiving ESP32 maps 0–100 to a servo pulse width → PCA9685 generates that pulse → the servo's internal controller drives its motor until its internal potentiometer says it has arrived.

Notice how much of that is just **number → different number**. That's most of embedded systems. The physical parts are simpler than they look; the work is in the mapping, the filtering, and the failure handling.

### Where latency actually goes

| Stage | Typical time |
|---|---|
| ADC read + filtering | < 1 ms |
| ESP-NOW transmit | 1–4 ms |
| Receive + map + I2C write to PCA9685 | < 1 ms |
| **Servo mechanically moving 60°** | **100–200 ms** |

The mechanics dominate by two orders of magnitude. **The electrical pipeline is essentially free.** Real responsiveness wins come from smarter motion — moving early, not overshooting, not fighting your own filter — from higher update rates, and eventually from better servos. Not from shaving microseconds off radio code. Measure before optimizing; a timestamp round-trip in Stage 1 proves this directly.

---

## 2. Part reference

### ESP32 dev board (ESP-WROOM-32)
A microcontroller — a whole computer on a chip, dual-core 240 MHz, WiFi and Bluetooth built in. No operating system: your code *is* the only thing running, in an infinite loop.

- Runs at **3.3 V logic**. Pins are **not 5 V tolerant** — feeding 5 V into a GPIO can kill it. Main way beginners destroy an ESP32.
- **ADC** reads voltages as a number **0–4095** (12-bit).
- ⚠️ **Critical:** ADC2 pins stop working when WiFi/ESP-NOW is active. Put analog sensors on **ADC1: GPIO 32, 33, 34, 35, 36, 39**. Ignoring this produces a maddening bug where the sensor works until the radio turns on.
- GPIO **34–39 are input-only** — fine for sensors, useless for driving anything.
- Serial Monitor baud is **115200**. Garbage characters = wrong baud.
- Some boards need **BOOT held** while the IDE prints "Connecting…" to flash.
- Default I2C pins: **GPIO 21 = SDA, GPIO 22 = SCL**.

### Flex sensor (SpectraFlex 55 mm)
A strip with conductive ink that cracks apart microscopically as it bends, so **resistance rises** when flexed. A variable resistor, nothing more.

- Roughly 25 kΩ flat, climbing substantially — often 2–4× — when bent hard. **Measure yours** (multimeter on Ω, probes on the pins, bend it). Record flat and fully-bent values in LOG.md; that's the first genuinely useful measurement of the project.
- Reads bend in **one direction only**, and the ink side matters. Note orientation before sewing it down.
- ⚠️ **Fragile at the base.** Solder tabs crack if the sensor flexes right at the connector. Anchor the last centimeter so bending happens along the strip.

### MPU6050 / GY-521 IMU
An **I**nertial **M**easurement **U**nit — 3-axis accelerometer + 3-axis gyroscope. The accelerometer feels gravity and acceleration; the gyroscope feels rotation rate. Used in Stage 2 for wrist/forearm orientation.

- I2C, default address **0x68**.
- **Gyro drift is the central concept.** A gyro measures *rate*, so getting angle means integrating over time — tiny errors accumulate and the angle wanders. The accelerometer doesn't drift (gravity is a fixed reference) but is noisy and useless during motion. The fix is fusing them: gyro short-term, accelerometer long-term (complementary filter or DMP).
- **Consequence:** pitch and roll are recoverable and stable. **Yaw will drift** — no magnetometer, so nothing anchors it. Design the control scheme so yaw drift isn't fatal, or add a re-zero button on the glove.

### Servos (SG90, MG996R)
A DC motor + gearbox + potentiometer + control circuit in one box. You send a *position* command and it drives itself there and holds. Three wires: **brown/black = ground, red = power, orange/yellow = signal.**

- **SG90:** plastic gears, ~1.8 kg·cm, a couple hundred mA moving. Prototyping and the claw.
- **MG996R:** metal gears, ~10 kg·cm, and the number that matters — **stall current approaches 2.5 A each.** Four stalling at once would far exceed the 5 A supply. Normal motion draws far less, but this is why the arm must never be commanded against a hard stop.
- Servos are **noisy power loads** — they yank current in spikes that dip the supply and reset the ESP32. Two defenses: separate power path, and a **470–1000 µF capacitor across the servo rail** near the PCA9685. The ELEGOO kit has capacitors; check polarity, the stripe is negative, backwards electrolytics pop.
- A servo told to hold a position it can't reach will buzz and cook itself. Buzzing = kill power.

### PCA9685 servo driver
A dedicated 16-channel PWM chip. The ESP32 says over I2C "channel 3, this pulse width," and the chip generates that signal continuously in hardware.

- Offloads PWM timing, gives clean simultaneous multi-servo control, and — most importantly — has a **separate V+ screw terminal for the servo rail**, physically separating servo current from the microcontroller.
- Default I2C address **0x40**. Logic side runs from 3.3 V; V+ takes the 5 V supply. **Grounds must be connected.**
- Ships with unsoldered headers and terminal block — this is the soldering job.

### Claw
Two jaws geared together, driven by one servo. One input, one degree of freedom.
⚠️ **Before assembling:** power the servo and command it to **90°**, then attach the horn with the jaws half-open. Assembling at a random servo position means only half the travel is usable and you'll have to take it apart.

### Power supply, starter kit, multimeter, wires
- **Supply:** powers servos *only*, via the PCA9685 screw terminal. **Check polarity with the multimeter before connecting** — reversed supply is an instant-kill mistake that takes ten seconds to rule out.
- **Starter kit:** resistors → voltage dividers; potentiometer → flex-sensor stand-in; capacitors → servo rail.
- **Multimeter — three settings you'll actually use:** continuity (beeps when connected; finds broken wires and shorts), DC volts (is the rail really 5 V?), ohms (characterizing the flex sensor).
- **Jumper wires:** an ESP32 dev board is wide enough to cover a breadboard's center channel, leaving no free holes on one side. Fixes: straddle two breadboards, or run female-to-male jumpers directly onto the pins.

---

## 3. The five concepts everything rests on

### A. Voltage dividers — how you read a resistor
A microcontroller can't measure resistance; it measures **voltage**. Put the flex sensor in series with a fixed resistor between 3.3 V and ground, read the junction:

```
3.3V ──[ flex sensor ]──┬──[ fixed R ]── GND
                        │
                        └──> ESP32 ADC pin (GPIO 32-39)
```

Junction voltage = `3.3 × R_fixed / (R_flex + R_fixed)`. Bend → R_flex rises → junction voltage **falls**. Maximum sensitivity when the fixed resistor is near the middle of the sensor's actual range — so measure the sensor first, then pick.

### B. PWM — how you command a servo
**P**ulse **W**idth **M**odulation: a repeating pulse where the *width* carries the message. Hobby servos expect a pulse roughly every 20 ms and read the width as position — conventionally ~1.0 ms = one extreme, ~1.5 ms = center, ~2.0 ms = the other. Real servos vary, so calibration means finding your specific servo's true endpoints and **not commanding past them**.

### C. I2C — how chips share two wires
Two wires, **SDA** (data) and **SCL** (clock), shared by every device; each device has an address. The PCA9685 (0x40) and MPU6050 (0x68) coexist on the same pins because their addresses differ.

**Day-one debugging tool:** an **I2C scanner sketch** prints every address it can see. If a device doesn't appear, the problem is wiring or power — not code. Saves hours.

### D. Common ground — the rule that breaks the most beginners
When two circuits are powered from different sources (USB-powered ESP32, wall-powered servo rail), **their grounds must be wired together**, or "3.3 V" on one side isn't measured from the same reference as the other and signals become meaningless. Symptoms of forgetting: random servo twitching, nonsense sensor readings, nothing quite working while everything looks correct.

**Power rules, memorized:**
1. Servo power comes from the 5 V supply, never from an ESP32 pin.
2. All grounds tie together.
3. Power off before rewiring. Every time.

### E. USB serial drivers — why the board needs one
The ESP32 communicates over **UART** — an old, simple protocol where bits go down a wire at an agreed rate (that's what 115200 baud means). Laptops only have USB, which is far more complicated. They don't speak the same language.

So every ESP32 dev board has a second tiny chip between the USB connector and the ESP32 that translates:

```
Laptop ──USB──> [CP2102 or CH340 bridge chip] ──UART──> ESP32
```

The **driver** is software on your computer that knows how to operate that bridge chip. Once installed, the board appears as a *virtual serial port* — `COM5` on Windows, `/dev/cu.usbserial-0001` on Mac. That port is the single channel for everything: uploads go out through it, Serial Monitor printouts come back through it.

**No driver → no port → the IDE can't see the board.** A charge-only USB cable produces an identical symptom, because the bridge chip never gets to introduce itself.

---

## 4. Day one: exact order of operations

Each step proves one thing, so when something fails you know precisely what broke.

**Step 0 — Inventory and inspect.** Open everything, check nothing's missing, photograph the pile for LOG.md. Check each board for bent pins.

**Step 1 — Blink.** Tools → Board → *ESP32 Dev Module*, correct port, upload the Blink example.
*Proves:* cable, driver, toolchain, board. **Don't proceed until this passes.**

**Step 2 — Serial hello.** A sketch printing a counter at 115200 baud.
*Proves:* you have a debugging channel — how you'll diagnose everything from here.

**Step 3 — Measure.** Multimeter: confirm the supply reads ~5 V and confirm polarity. Check continuity on a few jumper wires.
*Proves:* your power is safe to connect to anything.

**Step 4 — One servo sweeps.** One SG90, powered from the 5 V supply (not the ESP32), signal to a GPIO, **grounds tied together**, ESP32Servo library, 0°→180°→0°.
*Proves:* PWM, power architecture, common ground. **The "it's alive" moment.**

**Step 5 — Potentiometer → servo.** Read the pot on an ADC1 pin, `map()` 0–4095 → 0–180, write to the servo.
*Proves:* the entire Stage 1 control pipeline. Swapping in the flex sensor later is a two-wire change.

**Step 6 — Solder PCA9685 headers**, wire it up, run an I2C scanner, see 0x40, drive two servos at once.

---

## 5. Failure modes, decoded

| Symptom | Most likely cause |
|---|---|
| Board doesn't appear as a port | Charge-only USB cable; then driver |
| Upload fails at "Connecting…" | Hold BOOT during upload; wrong port |
| Serial Monitor shows gibberish | Baud isn't 115200 |
| ESP32 resets whenever a servo moves | Servo drawing from the ESP32, or no capacitor on the servo rail |
| Sensor fine until the radio turns on | Sensor on an ADC2 pin — move to GPIO 32–39 |
| Servo buzzes and gets hot | Commanded past its mechanical limit |
| Everything twitchy and nonsensical | Grounds not tied together |
| I2C device not found by scanner | Wiring or power, not code |
| Readings jump a few percent | Normal ADC noise — that's what filtering is for |
| Continuity test silent on wires that *should* connect | **Probe tips don't reach the clip inside a breadboard hole.** Park a spare male-male jumper in the hole and probe its free pin instead. Confirmed July 30. |
| Upload fails on one board, works on another | The board is dead. Same cable/port/sketch on a second board is the fastest way to prove it. |
| Servo ignores the first few degrees at each end | Servo dead band — the minimum pulse change its controller acts on. ~2° on spec parts, ~5° on cheap clones. Not fixable in software. |

---

## 6. Habits worth keeping

- **Log everything** — date, what was built, what broke, what fixed it, a photo of the wiring. This is what makes the eventual writeup good and the resume line real.
- **Photograph before disassembling.**
- **Change one thing at a time.** Two changes and a new bug means nothing was learned.
- **Comment pin assignments at the top of every sketch.** You will not remember which pin the claw was on.
- **Commit working code before experimenting**, so there's always a known-good state.
