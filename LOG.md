# Build Log

Append a new entry every working session. Date, what was built, what broke, what fixed it, and a photo of the wiring. This is what makes the eventual writeup good and the resume line real.

**Entry template:**

```
## YYYY-MM-DD — Title
**Goal:**
**Did:**
**Broke / learned:**
**Measurements:**
**Photos:**
**Next:**
```

---

## 2026-07-27 — Project defined, architecture locked

**Goal:** turn a vague vision into a buildable plan.

**Did:**
- Defined the full vision: glove-controlled arm, pinch→claw, extension mechanism, later FPV camera / voice / LLM, long-term EMG bracelet.
- Chose the method: **skeleton plan now, detailed plan per stage.**
- Locked the architecture: 2× ESP32, ESP-NOW wireless, PCA9685 servo driver, separate 5 V servo rail.
- Mapped stages 0–6.

**Learned:** the main early fork is servo class — cheap hobby PWM servos vs serial-bus servos with position feedback. Deferred to Stage 2; hobby servos are fine through Stage 4.

**Next:** select and order parts.

---

## 2026-07-28 — Parts selected and ordered; environment set up

**Goal:** get hardware moving and eliminate all software setup before it arrives.

**Did:**
- Reviewed Amazon search results and selected the full BOM (~$185). See HARDWARE.md.
- Caught two near-miss purchases: the **ZD10-100 is a pressure sensor, not a flex sensor**, and the **ALITOVE supply is 12 V, which would cook MG996Rs.**
- Installed Arduino IDE 2.3.10, esp32 board package 3.3.11, and all four required libraries plus dependencies.
- Installed the Silicon Labs CP210x USB serial driver.
- Solved 3D printing access: **Flower Mound Library Creation Lab, Prusa MK4, $0.10/g** — decided *not* to buy a printer.

**Broke / learned:**
- The CP210x installer **hung for 80+ minutes** on "Installing new driver…". It had actually succeeded; macOS was holding it at `[activated waiting for user]` pending manual approval in **Login Items & Extensions → Driver Extensions**. Resolved. Full writeup in SETUP.md.
- Learned what a USB serial driver actually is and why it's needed — see PRIMER.md §3E.

**Open item:** ⚠️ the **claw ($24.99) was not visible in the cart** — verify it was ordered, or Stage 1 has no end effector.

**Next:** parts arrive. Run the day-one sequence in PRIMER.md §4.

---

## 2026-07-30 — Parts arrived; Stage 0 begun

**Goal:** unbox, inventory, and get through the day-one sequence.

**Did:**
- Parts arrived and were inventoried. **ESP32 boards inspected — no bent pins, all good.**
- Wrote STAGE0.md: a beginner-level, step-by-step bench procedure covering breadboard basics, Blink, serial, multimeter use, first servo sweep, potentiometer→servo, PCA9685 soldering, I2C scan, and two-servo control. Each step has an explicit pass condition.
- Wrote seven commented sketches into `stage0/` — 01_blink, 02_serial_hello, 03_mac_address, 04_servo_sweep, 05_pot_servo, 06_i2c_scanner, 07_pca9685_two_servos.

**Broke / learned:**
- ❌ **The claw did not arrive — it was never ordered.** Resolves the July 28 open item, unfavourably. No impact on Stage 0; blocks the end of Stage 1. Replacement options recorded in HARDWARE.md; decision needed by ~Aug 1 to stay ahead of the Aug 3–5 flex sensor delivery.

**Next:** work through STAGE0.md steps 3–12. Record MAC addresses and the supply voltage in the table below.

---

## 2026-07-30 (evening) — Step 3 passed; one dead board found

**Goal:** get Blink uploading — prove cable, driver, toolchain, board.

**Did:**
- ✅ **Step 3 PASSES.** Blink running on board #2: blue LED blinking at 1 Hz, `tick`/`tock` printing at 115200.
- Confirmed both `/dev/cu.usbserial-0001` and `/dev/cu.SLAB_USBtoUART` belong to the same board by unplugging and re-listing.
- Tested all three ESP32s. **#2 and #3 work. #1 is dead.**

**Broke / learned:**

- **Two serial ports appear for one board.** macOS ships its own CP210x driver *and* the Silicon Labs one installed on the 28th, so both create a device node. Harmless — either port works. `usbserial-0001` is Apple's, `SLAB_USBtoUART` is Silicon Labs'.
- **Board #1 will not accept an upload.** `Failed to connect to ESP32: No serial data received` after ~40 connection attempts. Ruled out, in order: both serial ports (identical failure), holding BOOT during upload, the manual download-mode sequence (hold BOOT → tap EN → release BOOT → upload), USB hub (plugged direct), and power (red LED lit).
  The port enumerates, which proves the **CP2102 bridge chip is alive** — so the fault is the ESP32 itself, its link to the bridge, or the reset circuit. Not worth chasing; could in principle be flashed via an external USB-serial adapter wired to TX/RX/GND, but that's a curiosity, not a task.
- **The decisive test was swapping boards.** Same cable, same port, same sketch, same IDE config — board #2 connected in 4 dots where #1 never answered in 40. That's the "change one thing at a time" rule paying for itself: it split the problem in half in two minutes.
- **The onboard LED does work** on GPIO 2 on these ELEGOO boards.
- Serial Monitor showed nothing at first — the board had already booted and the monitor attached late. **Pressing EN to reset the board** made the output appear.

**Action:** claim a replacement or partial refund from Amazon for the dud board — well inside the return window from the July 28 order.

**Next:** Step 4 — upload `02_serial_hello.ino`. Should be quick now the upload path is proven.

---

## 2026-07-30 (late) — Steps 4–8 passed. **First servo motion.** 🎉

**Goal:** serial channel, multimeter, power verification, first servo sweep.

**Did:**
- ✅ **Step 4** — `02_serial_hello` running. Uptime counter plus two-way echo. Counter did not stutter when typing, confirming the `Serial.setTimeout(50)` fix works.
- ✅ **Step 6** — multimeter learned: continuity, DC volts, resistance.
- ✅ **Step 7** — supply measured **5.23 V**, polarity correct as labelled.
- ✅ **Step 8** — **SG90 sweeping under ESP32 control.** Signal on `D18` → breadboard column `10b`, servo powered from the wall supply, common ground tied. Stage 0's core demo.

**Wiring as built:**

| Signal | Path |
|---|---|
| Supply `+` | screw terminal → red jumper → `+` rail |
| Supply `–` | screw terminal → black jumper → `–` rail |
| Servo brown (ground) | white jumper → `–` rail |
| Servo red (power) | blue jumper → `+` rail |
| Servo orange (signal) | yellow jumper → column `10`, `a–e` block |
| ESP32 `D18` | → column `10b` |
| ESP32 `GND` | → `–` rail ← **common ground** |

**Broke / learned:**

- **Multimeter probe tips don't seat in breadboard holes.** Probing empty holes gave silence and looked like a wiring fault. The tips are too blunt to reach the clip below the plastic. **Fix: park a spare male-male jumper in the hole and touch the probe to its free pin.** Big target, solid contact. This wasted real time and will recur — remember it.
- **Verify the instrument before trusting the measurement.** Two jumpers in holes that are *definitely* the same strip should beep. If that control test fails, nothing else measured means anything. Same lesson as the dead board: test the thing you're testing with.
- **Breadboard power rails are sometimes split at the midpoint** — two independent strips per side, with a visible break in the printed line. Wasn't the culprit here, but worth knowing before it is.
- **The printed `+` / `–` on a breadboard are only ink.** What matters is which wires share a copper strip. Continuity is what proves it.
- **The centre channel splits every column** — `10a–10e` and `10f–10j` are separate. Two wires in "column 10" are not necessarily connected.
- Servo sweep is deliberately slow (`delay(15)` per degree, ~2.5 s per pass) so problems are visible before they become mechanical.

**Next:** Step 9 — `05_pot_servo.ino`, the potentiometer→servo pipeline. Calibrate real `ADC_MIN`/`ADC_MAX` and record them.

---

## 2026-07-30 (late) — Step 9 passed. Full control pipeline working.

- ✅ **Step 9** — potentiometer on `D34` (ADC1) driving the servo on `D18`. Knob turns, servo follows. This is the whole Stage 1 pipeline minus the radio: sensor → ADC → map → servo.
- Pot wiring: middle leg (wiper) → `D34`, outer legs → `3V3` and `–` rail. Outer legs are interchangeable; swapping them just reverses knob direction.
- ADC range measured at **0–4095**, so sketch defaults were already correct. See the measurements table for why that won't hold for the flex sensor.

**Learned:**

- **Female jumper ends exist only to grip ESP32 pins.** Anything breadboard-to-breadboard is male-to-male. Obvious in hindsight, not while wiring.
- **Only a potentiometer's middle leg is fixed** — it's the wiper and must go to the ADC pin. The outer two are interchangeable, and shaft orientation is purely mechanical.

**Remaining in Stage 0:** Step 10 (solder PCA9685 headers), Step 11 (I2C scan, expect `0x40`), Step 12 (two servos on the driver).

**✅ Gripper arrived** later the same day — it was simply late, not unordered. Bill of materials is now complete and Stage 1 is fully unblocked. **Do not assemble it before reading the 90°-horn note in HARDWARE.md.**

---

## Measurements to record when parts arrive

Fill these in — they're inputs to real design decisions later.

| Measurement | Value | Notes |
|---|---|---|
| Flex sensor #1 — resistance flat | | multimeter, Ω |
| Flex sensor #1 — resistance fully bent | | |
| Flex sensor #2 — flat / bent | | |
| Chosen voltage-divider fixed resistor | | aim near midpoint of the range |
| ADC reading — finger relaxed | | 0–4095 |
| ADC reading — full pinch | | |
| **Potentiometer raw ADC range** | **0 – 4095** (full span) | Pot wired `3V3`→wiper→GND swings the full rail, so both ADC endpoints are reachable and the sketch defaults stand. What's lost is *resolution* near the extremes — a slice of knob travel at each end sits pinned at 0 or 4095. Expect the flex sensor to be very different: a narrow band set by the fixed divider resistor, where calibration will actually matter. |
| 5 V supply actual measured voltage | **5.23 V** | measured unloaded at the screw terminals, polarity correct as labelled. Slightly high is normal with no load; expect it to sag under servo current. Well within SG90 (4.8–6 V) and MG996R (4.8–7.2 V) tolerance. |
| Claw servo — angle at fully open | | |
| Claw servo — angle at fully closed on a pencil | | |
| ESP-NOW round-trip latency | | timestamp echo test |
| **ESP32 #2 MAC address** | `b0:cb:d8:e8:66:e4` | ✅ working — needed for ESP-NOW pairing |
| **ESP32 #3 MAC address** | `70:4b:ca:27:a6:d8` | ✅ working |
| ~~ESP32 #1 MAC address~~ | — | ❌ board dead, never enumerated a MAC |

Boards are labelled with tape. **#2 and #3 are the working pair** — one becomes the glove, one the arm.
MACs were read straight off the esptool upload output, so sketch 03 wasn't needed for these two.
