# Project Plan

## Method

**Skeleton now, details per stage.** Neither extreme works for a first hardware project:

- A fully detailed upfront plan goes stale by week two, because a first-timer's assumptions about servo strength, print tolerances, and wiring pain are wrong in both directions.
- Pure improvisation fails too — parts have shipping lead times, wrong purchases cost money, and a few early architecture choices ripple through every later stage.

So: lock the architecture and stage map once (done), then plan each stage in detail only on arrival. Every stage ends in a **working demo**, which sustains momentum and produces post-able material.

---

## Stage map

### Stage 0 — Bench setup ⏳ *current — 9 of 12 steps done (July 30)*
Parts arrive, dev environment installed, one servo sweeps back and forth.
*Teaches:* wiring, PWM, power discipline, the upload/debug loop.
**Demo:** a servo moving. ✅ **achieved July 30**
*Remaining:* solder PCA9685 headers → I2C scan → two servos driven simultaneously. See STAGE0.md steps 10–12.

### Stage 1 — Pinch → claw
Flex sensor across thumb/index, ESP32 reads bend, drives the claw servo. **Wired first**, then split into two ESP32s talking over ESP-NOW.
*Teaches:* ADC, voltage dividers, filtering, wireless protocol, latency measurement.
**Demo:** wireless glove opens and closes a claw on the desk. This is the "it's alive" moment and the first genuinely post-able clip.

### Stage 2 — The arm
Print and assemble the arm. Add the MPU6050 at the wrist so arm orientation follows your arm. Map a second input to the elbow.
*Note:* the 90°-starting-elbow idea is correct — that geometry gives both forward reach and retraction from one joint.
**Demo:** first real pickup of an object off the desk.

### Stage 3 — Refinement + extension mechanism
Smoothing filters, deadbands, calibration routines. Design and build the reach-extension — the genuinely custom part of this project, with no off-the-shelf answer.
**Demo:** arm reaching a spot it previously couldn't.

### Stage 4 — Eyes
Camera on the wrist streaming to laptop/phone. FPV latency becomes the new optimization problem. Glasses are a later upgrade *of this stage*, not a separate mountain.
**Demo:** picking something up while looking only at the screen.

### Stage 5 — Ears
Wake word + voice commands mapped to recorded motion sequences ("hand me the pencil" as a canned routine).

### Stage 6 — Brains
LLM function-calling for high-level commands, and/or actual learned grasping.
**Branch:** the bracelet dream runs through **EMG muscle sensors** — a legitimate stretch branch off the glove rather than a replacement for it.

---

## Architecture decisions (locked)

| Decision | Choice | Why |
|---|---|---|
| Microcontroller | ESP32 (ESP-WROOM-32) | WiFi/BT built in, huge tutorial base, cheap, 3.3 V |
| Wireless protocol | **ESP-NOW** | Peer-to-peer, no router needed, ~1–4 ms, built into the ESP32 core (no library) |
| Topology | 2 nodes — glove + arm | Clean mental model; makes every bug answerable with "which side?" |
| Servo control | PCA9685 over I2C | Offloads PWM timing; **separates servo power from the MCU** |
| Servo class | Hobby PWM (SG90 / MG996R) | Cheap, adequate through Stage 4. See open question below. |
| Claw for v1 | Bought, not printed | Unblocks Stage 1 without printer access |
| Arm structure | Printed, from a proven open-source design | Designing from scratch as a first hardware project is a months-long detour |
| 3D printer | **Do not buy** — use library | Prusa MK4 at Flower Mound Library, $0.10/g. See HARDWARE.md |

---

## Control scheme (planned)

| Input | Output | Stage |
|---|---|---|
| Index finger flex | Claw open/close | 1 |
| Wrist IMU (pitch/roll) | Arm orientation | 2 |
| Second input — TBD | Elbow / extension | 2 |

The second input is either a **middle-finger flex sensor** or **wrist pitch**. Decide by testing which feels less like fighting yourself while the claw is also active. Two flex sensors were ordered so either path stays open.

---

## Open questions — decide later, with hardware in hand

1. **Elbow/extension input** — middle finger vs wrist pitch. *Decide: Stage 2, by feel.*
2. **Extension mechanism type** — rack-and-pinion telescoping forearm vs unfolding elbow/shoulder linkage. Both are printable. *Decide: Stage 3, after seeing how the arm actually behaves.*
3. **Servo class for Stage 6** — if serious robot-learning work is the goal, there's an argument for building around servos and geometry the LeRobot ecosystem supports (e.g. the **SO-101** open-source printable arm). Serial-bus servos with position feedback cost ~$15 each vs ~$5. *Decide: Stage 2, budget-influenced. Not urgent — hobby servos are fine through Stage 4.*
4. **Custom printed gripper** — the bought claw is a Stage 1 unblocker, not a forever part. A lighter printed replacement is likely once printer access exists. *Decide: Stage 3.*
5. **Voltage-divider fixed resistor value** — pick after measuring the actual flex sensor range (flat and fully bent). Target: fixed R near the midpoint of the sensor's range for maximum sensitivity. *Decide: when the flex sensors arrive, Aug 3–5.*

---

## Resolved questions

- ~~**Is the claw in the order?**~~ It arrived July 30, late. Bill of materials complete.
- ~~**Does the bench rig work?**~~ Yes — the full sensor → ADC → filter → `map()` → PWM → servo chain runs end to end, proven with a potentiometer standing in for the flex sensor. Swapping the sensor in is a two-wire change.

---

## Known risks

- **Weight at the end of the arm is the enemy.** Every gram at the gripper multiplies torque demand at every joint behind it. This is why the bought claw is the small-jaw size class, and why the recommended arm design keeps heavy servos at the base.
- **Library printing is trip-limited, not cost-limited.** 4 hr/day max, same-day pickup, no overnight jobs → a full arm is ~5–7 visits. Batch aggressively.
- **PLA creeps under sustained load.** Don't leave the arm parked holding something heavy for days; don't leave it in a hot car.
- **Flex sensors are fragile at the solder tabs.** Anchor the last centimeter so bending happens along the strip.
