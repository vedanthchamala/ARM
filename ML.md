# Machine Learning / LLM — Options

**Status: UNDECIDED.** Nothing here is committed. This file exists so that Stage 6 isn't
designed from scratch later, and so that a handful of cheap decisions made *early* don't
quietly close doors.

Current lean: **EMG bracelet** is the direction of interest. Everything else stays open.

Do not build any of this before Stage 3. Through Stage 2 the correct answer to
"should this be a model?" is **no** — a linear map, a deadband, and an exponential
smoothing filter solve glove→servo completely. Adding a neural net there is a resume line
that can't be defended in an interview.

---

## The one thing to do now (costs nothing, gates everything)

**Log timestamped CSV over serial from day one.**

Every sketch, starting with the first servo sweep, should print:

```
millis, flex_raw, imu_ax, imu_ay, imu_az, imu_gx, imu_gy, imu_gz, cmd_angle, pkt_tx_ms, pkt_rx_ms
```

Capture it to a file (Arduino Serial Monitor won't do this — use `screen`, `pyserial`, or
`minicom` piped to disk). Store runs in `data/YYYY-MM-DD_description.csv`.

Why: **every option below is bottlenecked on data, not on modeling.** By Stage 3 this
yields hours of paired human-motion / arm-motion data for free. Deciding at Stage 5 that
the data would have been useful means re-collecting all of it.

---

## The decision that actually matters — and when

**Servo class (PLAN.md open question #3) is the ML decision, not a budget decision.**

Hobby PWM servos (SG90 / MG996R) are **open-loop**: you know the angle you commanded, not
the angle that resulted. Any form of learning-from-demonstration needs ground-truth joint
positions, so hobby servos structurally rule out Option D below.

| | Hobby PWM (ordered) | Serial-bus (STS3215 class) |
|---|---|---|
| Cost each | ~$5 | ~$15 |
| Position feedback | none | yes |
| Options A / B / C / E | ✅ all fine | ✅ fine |
| Option D (imitation learning) | ❌ blocked | ✅ required |
| Ecosystem | roll your own | LeRobot works out of the box (SO-101 geometry) |

Delta to switch: roughly **+$100 at Stage 2**.

**Decide at Stage 2, framed as "is Stage 6 imitation learning a real goal?" — not as
"can I afford it?"** Hobby servos remain correct through Stage 4 either way, and the
current order is not wasted: they're the right parts for Stages 0–3 regardless.

---

## Options

Ordered by earliest sensible build point. None are committed.

### A. Latency prediction — *Stage 3+*

Total glove-to-motion lag = ESP-NOW round-trip + filtering + servo slew ≈ 40–80 ms.
Train a small model to predict hand state ~50 ms ahead from a recent window of flex + IMU,
so the arm begins moving before the motion finishes.

- **Type:** short-horizon time-series regression
- **Data:** free, from the logging above
- **Metric:** mean tracking error vs. the un-predicted baseline — hard, honest, graphable
- **Runs on:** ESP32 (tiny) or laptop
- **Verdict:** best ratio of real-ML to fits-this-project. Strongest non-EMG candidate.

### B. On-device gesture classification — *Stage 3+*

Classify discrete gestures — pinch, point, fist, rotate, open palm — from flex + IMU
instead of mapping continuously.

- **Type:** multi-class classification, few hundred parameters
- **Runs on:** ESP32-WROOM-32 via TensorFlow Lite Micro or Edge Impulse. Comfortably
  inside 520 KB SRAM at this size.
- **Side benefit:** resolves PLAN.md open question #1 — a "point" gesture toggles between
  claw mode and elbow mode, so one hand stops fighting itself for inputs.
- **Verdict:** cheap, useful, genuinely embedded. Good warm-up for Option E.

### C. Learned calibration / hysteresis correction — *Stage 3+*

Flex sensors have real **hysteresis** — bending toward a position and away from it give
different readings at the same true angle. A per-user regression model, or a Kalman filter
with a learned observation model, beats a static linear map.

- **Verdict:** solves a real, measurable annoyance. Modest scope. Try a Kalman filter
  first; only reach for a model if it isn't enough.

### D. Imitation learning / behavior cloning — *Stage 6, gated on servo class*

The underappreciated one: **the glove is a teleoperation rig, so every session driving the
arm generates labeled (observation, action) pairs for free** — thousands per minute.
Record ~50 demonstrations of a task, train a policy, arm performs it without the glove.

- **Ecosystem:** LeRobot (ACT, Diffusion Policy). Requires SO-101-compatible geometry and
  serial-bus servos to avoid writing a driver layer from scratch.
- **Requires:** Option D column above — joint position feedback. **Blocked on hobby servos.**
- **Verdict:** the single most impressive possible output of this project, and the most
  expensive in both money and scope. Decide at Stage 2.

### E. EMG bracelet — *branch, current lean* ⭐

The long-term dream from README: no finger sensors, just muscle sensing.

**ML is not optional here — it is the entire mechanism.** Raw surface EMG is noisy and
there is no threshold that decodes intent; sEMG gesture decoding *is* a classification
problem. Unlike A–C, this can't be sidestepped with a filter.

- **Type:** classification over windowed multi-channel EMG
- **Hardware:** MyoWare 2.0 sensors (~$40 each) are the standard hobbyist entry point;
  3+ channels for useful discrimination. Electrode placement matters more than the model.
- **Known hard parts:** signal quality varies with skin, sweat, and electrode position;
  models often need per-session recalibration; cross-day generalization is a real
  research problem, not a tutorial problem.
- **Path in:** Option B first. Gesture classification on flex+IMU is the same problem
  shape with a vastly cleaner signal — build the classification pipeline where debugging
  is easy, then swap the sensor.
- **Verdict:** the direction of interest. Runs as a **branch off the glove, not a
  replacement** — keep the glove working as the known-good reference while EMG is unreliable.

### F. LLM layer — *Stage 6*

Runs on the laptop, never on the ESP32.

Define a primitive set — `move_to`, `grasp`, `release`, `home`, `replay_demo` — and let a
model sequence them from natural language via function calling. The ESP32 exposes those
primitives over serial or WiFi; the LLM never touches servo angles.

Composed with Stage 4's wrist camera, a VLM grounds "pick up the red one" to pixel
coordinates → inverse kinematics → move.

- **Verdict:** Stages 4, 5, and 6 are really one system. Lowest technical risk of anything
  here, and the most demo-able. Also the least novel.

---

## Open questions

1. **Is Stage 6 imitation learning a real goal?** Determines servo class. *Decide: Stage 2.*
2. **EMG channel count and sensor choice.** *Decide: whenever the EMG branch actually starts.*
3. **On-device vs laptop inference** for Options A/B. ESP32 keeps it self-contained and
   is the better story; laptop is easier to iterate on. *Decide: at build time, per option.*
4. **Does Option C get solved by a plain Kalman filter?** Try that before training anything.

---

## Rejected / avoid

| Idea | Why not |
|---|---|
| Neural net for flex→servo angle mapping | A linear map plus deadband plus smoothing is a complete solution. ML here is decorative. |
| Running an LLM on the ESP32 | Not physically possible at any useful size. Laptop, always. |
| Starting with EMG instead of the glove | No known-good reference to debug against. Build the glove first. |
| Collecting data "later, when the model is needed" | Data collection is the bottleneck. Log from day one — it's free. |
