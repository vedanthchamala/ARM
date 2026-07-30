# Glove-Controlled Robotic Arm

A wearable-glove-controlled robotic arm with a pinch-actuated claw, an extension mechanism for reach, and — later — FPV camera control, voice commands, and an LLM layer.

**Owner:** Vedanth · **Started:** July 27, 2026 · **Location:** Lewisville, TX

---

## Read this first (for a new chat picking this up)

| File | What's in it |
|---|---|
| **README.md** ← you are here | Vision, current status, immediate next actions |
| **PLAN.md** | Stage roadmap 0–6, architecture decisions, open questions |
| **HARDWARE.md** | Bill of materials, part reference, 3D printing plan, rejected options |
| **PRIMER.md** | Technical fundamentals — how the system works, electronics concepts |
| **ML.md** | ML/LLM options for Stage 6 — **all undecided.** EMG bracelet is the current lean |
| **SETUP.md** | Dev environment state, driver install record, verification commands |
| **STAGE0.md** | Step-by-step bench procedure for Stage 0, written for a total beginner |
| **LOG.md** | Dated build log — append every session |
| **stage0/** | Seven commented Arduino sketches, one per Stage 0 step |

---

## The vision

Wear a glove, and a robotic arm on the desk mirrors your hand. Pinch thumb-to-index and the claw closes on whatever it's over — pencil, paper, small object. Move your arm and it follows. An extension mechanism lets it reach spots your arm can't.

Later stages: a wrist-mounted camera streaming FPV to a laptop or phone (eventually to glasses), voice commands ("hand me the pencil"), and an LLM layer for high-level instruction. Long term, the dream version is a **bracelet** instead of a glove — no finger sensors, just muscle sensing (EMG), with the arm responding as if it were your own hand.

**Why:** hands-on exposure to hardware and embedded systems, a real latency/optimization problem to chew on, a genuinely fun challenge, and a portfolio/resume project worth posting about.

**Background:** strong software, **no prior hardware experience.** Docs are written accordingly — assume nothing about electronics is already known.

---

## Current status — as of July 30, 2026

**Stage:** 0 (bench setup) — **9 of 12 steps complete.**

✅ **Done**
- Project method chosen: skeleton plan now, detailed plan per stage
- Full architecture decided (2× ESP32, ESP-NOW wireless, PCA9685 servo driver)
- Parts ordered, delivered, and inventoried (~$185). **Bill of materials complete** — the gripper arrived July 30 after an initial scare.
- Arduino IDE 2.3.10, esp32 board package 3.3.11, all 4 required libraries, CP210x driver
- 3D printing access solved: Flower Mound Library Creation Lab, Prusa MK4
- **Firmware upload path proven** — Blink and serial both running on real hardware
- **Two working ESP32s identified and labelled**, MAC addresses recorded in LOG.md
- **Power supply verified** at 5.23 V with correct polarity
- **First servo motion** — PWM, separate servo power rail, common ground
- **Full control pipeline working** — potentiometer → ADC → filter → `map()` → servo

⚠️ **Known issues**
- **ESP32 board #1 is dead.** Won't accept an upload on either port, with auto-reset or manual download mode. USB bridge enumerates, so the fault is the ESP32 itself. Amazon replacement claim pending. Two working boards is enough — the project needs two.
- Servos exhibit a ~5–6° dead band. Normal for cheap clones, not a fault, addressed properly in Stage 3.

⏳ **In flight**
- **Flex sensors arrive Aug 3–5** — the last outstanding delivery

---

## Immediate next actions

1. **Finish Stage 0** — steps 10–12 in STAGE0.md: solder the PCA9685 headers, I2C scan (expect `0x40`), then two servos driven simultaneously. Needs a fresh session with the soldering iron; practise on a spare header strip first.
2. **Do not assemble the gripper** until its servo has been commanded to 90° and the horn fitted with the jaws half-open. Procedure in HARDWARE.md.
3. **File the Amazon claim** for the dead ESP32 while inside the return window from the July 28 order.
4. **Install PrusaSlicer** and load the *Original Prusa MK4 Input Shaper, 0.4 nozzle* profile with PLA.
5. **Call or visit the library** to learn how far out the 3D printer books — that lead time is an input to the Stage 2 schedule.
6. **Start the GitHub repo** — `stage0/` already exists locally and can be pushed as-is.

**Then, when the flex sensors land Aug 3–5:** Stage 1 begins. Measure each sensor flat and fully bent with the multimeter, pick a fixed divider resistor near the midpoint, and swap the potentiometer out for the sensor — a two-wire change to the rig that already works.

---

## The one-paragraph technical summary

Two ESP32 microcontrollers talk over **ESP-NOW** (peer-to-peer, no router, ~1–4 ms). The **glove ESP32** reads a flex sensor through a voltage divider on an ADC1 pin and an MPU6050 IMU over I2C, filters the values, and transmits a small packet. The **arm ESP32** receives it, maps values to servo angles, and drives a **PCA9685** over I2C, which generates PWM for the servos. Servos are powered from a separate **5 V 5 A supply** wired to the PCA9685's V+ terminal — never from the ESP32 — with all grounds tied together.
