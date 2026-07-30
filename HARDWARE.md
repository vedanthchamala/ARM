# Hardware

## Bill of materials — ordered July 28, 2026

| Item | Exact product | Price | Status |
|---|---|---|---|
| Microcontrollers | ELEGOO 3PCS ESP32 Dev Boards, ESP-WROOM-32, USB-C | $16.99 | ordered |
| Flex sensors ×2 | NEW SpectraFlex Flex Sensor by Spectra Symbol, 55 mm, MP male pins | $10.88 ea + $4.50 ship | **arrives Aug 3–5** |
| IMU | HiLetgo 3pcs GY-521 MPU-6050 | $11.79 | ordered |
| Micro servos | Beffkkip 10 Pcs SG90 9 g | $18.99 | ordered |
| Big servos | Deegoo [4-Pack] MG996R 55 g metal gear | $17.98 | ordered |
| Servo driver | 1pc PCA9685 16-CH 12-bit PWM | $6.99 | ordered |
| Power supply | 5V 5A 25W with screw terminal & 5.5×2.5 mm plug | $9.99 | ordered |
| Starter kit | ELEGOO Electronic Fun Kit Bundle, 235 items | $9.99 | ordered |
| Multimeter | AstroAI M4K0R, TRMS 4000 counts, auto-ranging | $18.99 | ordered |
| Soldering iron | 60 W kit, 10-in-1, adjustable temp | $13.99 | ordered |
| Jumper wires | ELEGOO 120 pcs Dupont M-F / M-M / F-F | $6.98 | ordered |
| **Claw** | **Professional Metal Robot Arm/Gripper/Clamp with High Torque Servo** | **$24.99** | ✅ **ARRIVED July 30** (late — was missing from the first delivery) |

**Total ≈ $185** as delivered. Bill of materials complete; nothing outstanding.

### ⚠️ Assembly note — read before building the gripper

**Command the servo to 90° and attach the horn with the jaws half-open.** Assembling at an arbitrary servo position leaves only half the travel usable, and fixing it means taking the gripper apart again.

Procedure:

1. Wire the gripper's servo on the bench, alone, before any mechanical assembly.
2. Run a sketch that writes a fixed **90°** and leaves it there.
3. With the servo holding 90°, fit the horn so the jaws sit **half-open**.
4. Then assemble the rest and find the true fully-open / fully-closed angles empirically — widen slowly, stop at the first sign of buzzing, and record both in LOG.md.

Other notes: it's metal rather than acrylic (acrylic cracks when overtightened), small-jaw class deliberately, and ships with its own MG996R-class servo — so the 4-pack provides spares. Expect poor instructions; the 3.4★ rating is about documentation, not the mechanism, which is one servo driving gear-synced jaws.

### Still needed from around the house
- Thin glove (golf or work glove) to mount sensors on
- USB-C **data** cable (charge-only cables are a classic failure)
- Small USB power bank — makes the glove side wireless in Stage 1
- Small Phillips screwdriver set + needle-nose pliers (for claw assembly)

### Deferred purchases (Stage 2)
- M3 screw/nut assortment — ~$12
- 608 skate bearings for base/shoulder — ~$10
- Aluminum rod or tube, if a long stiff forearm is wanted

---

## Why each part was chosen

**ELEGOO ESP32 3-pack** — 4.7★/439 reviews, USB-C (better than micro-USB), three boards covers glove + arm + spare. Deliberately chose classic **ESP-WROOM-32 over ESP32-S3**: the S3 is newer, but the WROOM-32 has vastly more tutorials and every ESP-NOW example targets it.

**SpectraFlex flex sensors** — Spectra Symbol is the original manufacturer (they made the sensors in the Nintendo Power Glove). Also the *fastest* option available: Aug 3–5 vs Aug 6–25 for everything else.

**HiLetgo MPU-6050 3-pack** — Overall Pick, 784 reviews. Three because these clone boards ship DOA at a nonzero rate.

**Claw ($24.99)** — chosen mostly by elimination. Nearly every other real gripper shipped Aug 5–26; this one shipped next-day. Includes its own servo (MG996R class, so the 4-pack provides spares). Metal not acrylic — laser-cut acrylic claws crack when a beginner overtightens. Small-jaw size class deliberately, because end-effector weight multiplies torque demand at every joint behind it. **On the 3.4★:** no claw kit in this category rates above ~3.6 — people rate the terrible instructions, not the mechanism, which is one servo driving gear-synced jaws.

**MG996R 4-pack** — maps exactly onto base / shoulder / elbow / wrist.

**PCA9685** — one is enough; the 2-packs were needless. Key feature is the separate V+ screw terminal that physically isolates servo current from the microcontroller.

**5V 5A supply** — the included screw-terminal adapter wires straight into the PCA9685's power input.

**ELEGOO Fun Kit** — the resistors are for voltage dividers, the **potentiometer is the flex-sensor stand-in** until Aug 3–5, the capacitors are for the servo rail.

**AstroAI M4K0R** — auto-ranging for $4 more than the classic model; worth it for a first meter.

---

## ⚠️ Rejected options — do not buy these

| Item | Why not |
|---|---|
| **ZD10-100 "Flex Sensor" $7.72** | It's a **pressure/force sensor** with "flex" in the title. Wrong part entirely. |
| **ALITOVE 12V 5A supply $12.99** | **12 V will cook MG996R servos.** The project needs 5 V. |
| ESP32-S3 dev boards | Fewer tutorials; ESP-NOW examples target WROOM-32 |
| $135 youyeetoo bionic gripper | 2.0★ |
| $35.99–38.99 wave-edge claws, 9" opening | Bigger = heavier; end-effector weight is the enemy |
| Acrylic claw kits | Crack when overtightened |
| Buying a 3D printer | Library has a Prusa MK4 — see below |

---

## 3D printing

### Access: Flower Mound Public Library — Creation Lab
Source: flowermound.gov/2071/3D-Printing

- **Printer:** Original Prusa MK4, **0.4 mm nozzle**, Input Shaper profile
- **Filament:** PLA only, **library's supply only** — no outside filament. Color availability varies.
- **Cost:** $0.10 per gram
- **Reservations:** in person only, **max 4 hours per day**
- **Pickup:** jobs must be picked up and paid for the **same day**
- **No file submissions** — the Creation Lab no longer accepts them
- Slice at home with **PrusaSlicer** (free); staff will help slice in person
- Build volume ≈ 250 × 210 × 220 mm *(verify)*

**Implication:** the constraint is **trips, not dollars.** An arm is ~20+ hours of print time → roughly **5–7 separate visits**. Estimated total cost $40–60.

### Tactics
- Slice at home first — PrusaSlicer gives exact time and gram estimates, so you can pack plates to just under 4 hours and know the cost in advance.
- **Layer height is the biggest lever:** 0.3 mm instead of the default 0.2 mm nearly halves print time on chunky structural parts at negligible strength cost. Keep 0.2 mm only for parts with tight-fitting servo pockets.
- **First visit should be short and diagnostic:** print one servo-mount bracket + a fit-test coupon, and **bring an actual MG996R and the claw** to test-fit on the spot. Printer tolerances vary; discover a 0.3 mm problem on a 20-minute test piece, not after five sessions.
- Design **forgiving, not precise** — slots instead of exact holes, adjustable screw positions, deliberate slop you can shim. On a borrowed printer you want v1 adjustable enough to avoid needing a v2.
- PLA is fine for this arm. No PETG option here, so design around PLA creep.

### What to print vs buy
**Print:** link arms, servo brackets, joint housings, base plate — the custom geometry. Roughly 15–25 parts.
**Buy:** screws, nuts, bearings, smooth sliding surfaces, anything needing tight tolerance or low friction. Servo horns come with the servos.

### Recommended v1 design: EEZYbotARM MK2
Free on Thingiverse/Printables. Designed around MG996R-class joint servos and an SG90 gripper — i.e. exactly what was ordered. One of the most-built printed arms, so assembly help is everywhere. **Verify the current bill of materials on the model page.**

Its key idea worth studying regardless: a **parallel linkage** that keeps the heavy shoulder and elbow servos down at the base instead of hanging out on the arm.

**Do not design v1 from scratch.** Print a proven design, get it moving, then modify. The extension mechanism is where custom CAD time should go — that's the part with no off-the-shelf answer and the part that's genuinely yours in the writeup.

### Fallback if printing bottlenecks
Hardware-store parts cover a lot of the extension mechanism: small drawer slides, aluminum tube, threaded rod. Less elegant, arrives tomorrow, works.

### Free CAD options
Tinkercad (easiest), Onshape (real parametric CAD, free for hobbyists), Blender (not ideal for mechanical parts).
