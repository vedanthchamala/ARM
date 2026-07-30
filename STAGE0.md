# Stage 0 — Bench Setup

**Goal:** go from a pile of sealed boxes to two servos moving under software control.
**Written for:** someone who has never wired a circuit or uploaded firmware before. Nothing is assumed.

---

## How to use this document

Work top to bottom. **Do not skip ahead**, even when a step looks trivial.

Every step is designed to prove exactly one thing. That's not busywork — it's the entire debugging strategy. If you wire the whole project at once and it doesn't work, you have twenty suspects and no way to narrow them down. If you add one thing at a time and it breaks, the thing you just added is the culprit. That is the difference between an afternoon and a week.

Each step below has a ✅ **PASS** line. Don't move on until you've seen it.

### Three rules, memorised before you touch anything

1. **Servo power comes from the wall supply, never from an ESP32 pin.**
2. **All grounds tie together.** Always.
3. **Power off before rewiring.** Every single time, including "I'm just moving one wire."

### One rule about the ESP32 specifically

**ESP32 pins are 3.3 V. They are not 5 V tolerant.** Putting 5 V into a GPIO pin can permanently kill the chip. The 5 V rail is for servos and nothing else. This is the most common way a first project ends early.

---

## Step 0 — Set up the workspace

Before opening anything.

1. **Clear a desk zone you can leave wired up for weeks.** Not the kitchen table. A project that has to be disassembled every night dies within two weeks — this is the single most reliable predictor of a hobby project failing.
2. **Get decent light** and something to hold small parts (a bowl, an ice cube tray, a muffin tin).
3. **Open your phone camera.** You are going to photograph a lot. Photos of working wiring are how you recover after you take something apart.

---

## Step 1 — Inventory and inspect

Open every package. Lay everything out. Take one wide photo of the whole pile — that's your Stage 0 opening image for the writeup later.

**Check against the BOM in HARDWARE.md.** Expected:

- 3× ESP32 dev boards ✅ *(confirmed — they look good)*
- 3× MPU-6050 IMU boards
- 10× SG90 micro servos
- 4× MG996R metal-gear servos
- 1× PCA9685 servo driver (headers will be **loose, not soldered** — that's normal)
- 1× 5 V 5 A power supply with a screw-terminal adapter
- ELEGOO Fun Kit (resistors, capacitors, potentiometers, breadboards, LEDs)
- Multimeter, soldering iron kit, jumper wires
- Claw / gripper ✅ *(arrived July 30, later than the rest)*

**Inspect each ESP32:** look along the pin headers from the side. Any pin bent out of line gets straightened gently with needle-nose pliers *before* it goes into a breadboard.

⚠️ **Don't assemble the gripper yet.** It needs its servo commanded to 90° *before* the horn goes on, or half its travel is lost. Full procedure is in HARDWARE.md. Stage 0 doesn't need it either way.

> 📓 **Log it.** Open LOG.md and start today's entry now, while it's fresh.

---

## Step 2 — Understand the breadboard *(5 minutes, saves hours)*

A breadboard is a grid of holes with metal clips hidden underneath. Holes connected by a clip are electrically the same point. You are not "plugging things in" — you are joining wires without soldering.

```
        ┌──────────────────────────────────────────┐
  + ────┤ ● ● ● ● ● ● ● ● ● ● ● ● ● ● ● ● ● ● ● ●  │  ← power rail (all connected
  - ────┤ ● ● ● ● ● ● ● ● ● ● ● ● ● ● ● ● ● ● ● ●  │  ← ground rail   left to right)
        │                                          │
        │ ● ● ● ● ●   ● ● ● ● ●   ● ● ● ● ●        │  ┐
        │ ● ● ● ● ●   ● ● ● ● ●   ● ● ● ● ●        │  │ each COLUMN of 5
        │ ● ● ● ● ●   ● ● ● ● ●   ● ● ● ● ●        │  │ is connected
        ├─────────── centre channel ───────────────┤  ┘ vertically
        │ ● ● ● ● ●   ● ● ● ● ●   ● ● ● ● ●        │
        │ ● ● ● ● ●   ● ● ● ● ●   ● ● ● ● ●        │
        │                                          │
  + ────┤ ● ● ● ● ● ● ● ● ● ● ● ● ● ● ● ● ● ● ● ●  │
  - ────┤ ● ● ● ● ● ● ● ● ● ● ● ● ● ● ● ● ● ● ● ●  │
        └──────────────────────────────────────────┘
```

Two facts that matter:

- **The long rails run horizontally** and are for power and ground. The **short columns of five run vertically** and are for connecting components.
- **The centre channel is a divide.** Nothing crosses it. That gap exists so chips can straddle it with each side's pins isolated.

⚠️ **The ESP32 problem:** an ESP32 dev board is wide enough that when it straddles the centre channel it covers *all* free holes on one side. You then have nowhere to plug wires into its pins. Two fixes:

- **Easiest:** don't breadboard the ESP32 at all. Use **female-to-male jumper wires** — female end pushes onto the ESP32's pin, male end goes into the breadboard.
- Or push two breadboards together side by side so the board straddles the seam.

Do the female-to-male approach for Stage 0. It's less elegant and much faster.

---

## Step 3 — Blink

**Proves:** your USB cable carries data, the driver works, the toolchain compiles, and the board accepts uploads.
**Wiring:** none.

1. **Plug one ESP32 into your Mac with a USB-C cable.** It must be a **data** cable. A charge-only cable produces the exact same symptom as a broken board, which is a miserable hour to lose. If you have any doubt, use the cable that came with a phone or a hard drive, not a wall-charger cable.
2. **Confirm the Mac sees it.** Open Terminal and run:
   ```bash
   ls /dev/cu.*
   ```
   You want a line containing `cu.usbserial-` or `cu.SLAB_USBtoUART`. **This is the only test that matters** — if that port doesn't exist, no amount of clicking in the Arduino IDE will help. Run it once with the board unplugged and once plugged in; the new entry is your board.
   - Nothing new appears? → try a different cable first, then see the CH340 note in SETUP.md.
3. **Open Arduino IDE.** Tools → Board → esp32 → **ESP32 Dev Module**. Tools → Port → the port you just identified.
4. **Open the sketch:** `Arm/stage0/01_blink/01_blink.ino`
5. **Click Upload** (the → arrow, top left). First compile takes a minute or two.
6. If it hangs on `Connecting........___`: **hold down the BOOT button** on the ESP32 while that text is printing, release once upload starts. Some boards need this every time; it's not a fault.
7. Open **Tools → Serial Monitor**, set baud to **115200** (dropdown, bottom right).

✅ **PASS:** the small blue onboard LED blinks once per second, and the Serial Monitor prints alternating `tick` / `tock`.
*If the LED doesn't blink but the text prints, that's still a pass — your board just wires its LED elsewhere.*

> **Do not proceed until this passes.** Everything downstream assumes it.

---

## Step 4 — Serial hello

**Proves:** you have a working debugging channel — the tool you'll use to diagnose everything from here on.
**Wiring:** none.

1. Open and upload `Arm/stage0/02_serial_hello/02_serial_hello.ino`
2. Open Serial Monitor at 115200.
3. Type anything into the input box at the top and press Enter.

✅ **PASS:** an uptime counter increments once per second, and whatever you type is echoed back.

**Gibberish characters** = baud rate isn't 115200. Nothing is broken.

Sit with this for a second, because it's the actual lesson: from now on, when something misbehaves, the move is always *print the value and look at it*. Not guess. Not rewrite. Print it.

---

## Step 5 — Record both MAC addresses

**Why now:** it takes two minutes and saves confusion in Stage 1, where the glove must address the arm board by its permanent hardware ID.

1. Upload `Arm/stage0/03_mac_address/03_mac_address.ino` to the **first** ESP32. Copy the address from Serial Monitor.
2. **Put a piece of tape on that board labelled "1".**
3. Unplug, plug in the **second** ESP32, upload the same sketch, record it, label it "2".

> 📓 Write both into the measurements table at the bottom of LOG.md.

---

## Step 6 — Learn the multimeter *(before it matters)*

You have three settings you'll actually use. Practise each one now, on things that can't be damaged, so you're not learning the tool during a real problem.

**Setup:** black probe always goes in the **COM** jack. Red probe goes in the **VΩmA** jack. (The third jack, usually 10A, is for measuring current — you won't need it in Stage 0.)

| Setting | Dial symbol | What it does | Practise on |
|---|---|---|---|
| **Continuity** | 🔊 or •))) | Beeps when the two probes are electrically joined | Touch the probes together — it should beep. Then probe both ends of a jumper wire. |
| **DC volts** | V⎓ or DCV | Measures voltage | A AA battery — should read ~1.5 V |
| **Ohms** | Ω | Measures resistance | Any resistor from the kit |

Continuity is the one you'll reach for most. A jumper wire that looks perfect but is broken inside its insulation is a real and maddening failure — the beep finds it in two seconds.

---

## Step 7 — Verify the power supply ⚠️

**This is the ten-second check that prevents an instant-kill mistake.** A reversed supply destroys the PCA9685 the moment it's connected.

1. **Don't plug the supply into anything yet.** Attach the screw-terminal adapter to the barrel plug, then plug the supply into the wall.
2. Multimeter on **DC volts**.
3. **Red probe on the terminal marked `+`, black probe on the terminal marked `–`.**
4. Read the display.

✅ **PASS:** approximately **+5 V** (4.9–5.2 is fine).

- **Reads about −5 V?** The terminals are labelled wrong, or you swapped probes. Swap the probes; if it now reads +5 V with red on the `–` terminal, **the labels are lying** — mark the real polarity on the adapter with a Sharpie right now.
- **Reads 12 V?** Wrong supply. Stop. 12 V will destroy the MG996R servos.
- **Reads 0 V?** Screws not tight on the wire, or the adapter isn't seated.

5. **Unplug the supply from the wall.** It stays unplugged while you wire.

> 📓 Record the measured voltage in LOG.md.

---

## Step 8 — One servo sweeps 🎉

**Proves:** PWM, the power architecture, and common ground — three of the four things that break beginners, in one step. This is the "it's alive" moment.

### Wire it, with the supply unplugged

Take **one SG90** (the small blue plastic one). It has three wires:

| Wire colour | Meaning | Goes to |
|---|---|---|
| **Brown** | Ground | breadboard **ground rail** |
| **Red** | +5 V power | breadboard **+ rail** |
| **Orange** | Signal | **ESP32 GPIO 18** |

Then:

- Wall supply **+** → breadboard **+ rail**
- Wall supply **–** → breadboard **ground rail**
- **ESP32 GND pin → breadboard ground rail** ← **THE COMMON GROUND WIRE**

That last wire is the one everyone forgets. The ESP32 is powered by USB from your laptop; the servo is powered by the wall. Two separate power systems. Without a shared ground they don't agree on what "0 volts" means, and the signal on GPIO 18 becomes meaningless. The symptom is *random twitching while everything looks correctly wired* — which is exactly the kind of bug that makes people quit.

The SG90 comes with a female-ended connector, so male-to-male jumper wires push into it directly.

### Then

1. **Check your wiring against the list above once more, out loud.** Genuinely — reading it aloud catches things your eyes skip.
2. Upload `Arm/stage0/04_servo_sweep/04_servo_sweep.ino` (the ESP32 is USB-powered, so it can be programmed before the wall supply is on).
3. **Now plug in the wall supply.**

✅ **PASS:** the servo horn sweeps smoothly back and forth, continuously.

🚨 **If it buzzes, grinds, or gets warm — unplug the supply immediately.** Buzzing means the servo is being told to go somewhere it physically can't, so it's stalling and heating. Narrow `PULSE_MIN_US` / `PULSE_MAX_US` in the sketch and retry. Note it's the *pulse width* values that control how far the servo actually tries to travel — the degree numbers are just mapped onto whatever range you set there, so narrowing the degrees alone won't save you.

| Symptom | Cause |
|---|---|
| Nothing at all | Check the signal wire is on GPIO 18; check the common ground wire |
| Twitchy, erratic | Grounds not tied together |
| ESP32 keeps resetting | Servo drawing power from the ESP32 instead of the wall supply |

> 📓 **Photograph this wiring** before you change anything, and log it. Stage 0's demo is a video of this servo moving.

---

## Step 9 — Potentiometer → servo

**Proves:** the entire Stage 1 control pipeline. Sensor → number → mapped value → motion. When the flex sensors land Aug 3–5, swapping them in is a two-wire change.

**Power off first.** Unplug the wall supply.

The potentiometer (small knob, three legs, from the ELEGOO kit) is a voltage divider you can turn by hand — exactly what a flex sensor is, except you control it deliberately.

| Potentiometer leg | Goes to |
|---|---|
| Outer leg 1 | **ESP32 3.3 V pin** ⚠️ *not 5 V* |
| Middle leg (wiper) | **ESP32 GPIO 34** |
| Outer leg 2 | ground rail |

Servo stays exactly as it was.

⚠️ **Two things that will cost you a board:**

1. **The potentiometer's power leg goes to the ESP32's 3.3 V pin, not the 5 V rail.** GPIO 34 is not 5 V tolerant.
2. **GPIO 34 is an ADC1 pin, and analog sensors must live on ADC1: GPIO 32, 33, 34, 35, 36, 39.** ADC2 pins silently stop working the instant the WiFi radio turns on. Use one now and Stage 0 works perfectly, then Stage 1's wireless code breaks it in a way that looks impossible.

Upload `Arm/stage0/05_pot_servo/05_pot_servo.ino`, plug the supply back in, open Serial Monitor.

✅ **PASS:** turning the knob moves the servo, and the Serial Monitor shows `raw`, `smoothed` and `angle` tracking your hand.

**Watch the numbers, not just the servo.** `raw` jitters by a few counts even when you're not touching the knob — that's normal ADC noise, and it's why `smoothed` exists. Notice that `smoothed` lags slightly behind `raw`. That tradeoff — noise versus lag — is the whole subject of Stage 3, and you can see it right here.

**Then calibrate.** Turn the knob slowly to each extreme and watch the `raw` column. You will find it does **not** span 0–4095: the ESP32's ADC saturates around 3.1 V, so the reading pins at 4095 well before the knob stops turning, and it never quite reaches 0 at the bottom. Put your two real numbers into `ADC_MIN` / `ADC_MAX` at the top of the sketch and re-upload — the servo should now use your full range of motion.

That is a small thing here and a large one in Stage 1. The flex sensor's usable span is much narrower, and skipping this step there throws away most of your resolution.

> 📓 Record the raw ADC value at each end of the knob's travel.

---

## Step 10 — Solder the PCA9685 headers

Your first soldering job, and a forgiving one: big pads, wide spacing.

The PCA9685 ships with the pin headers and the green screw-terminal block **loose in the bag**. They have to be soldered on before the board is usable.

**If you've never soldered:** watch one video first (search "how to solder header pins"), and **practise on a spare header strip from the ELEGOO kit** before touching the real board. Ten minutes of practice is the difference between clean joints and a mess.

The short version:

1. Set the iron to **~350 °C** and let it fully heat.
2. **Tin the tip** — melt a little solder onto it, wipe on the sponge. A shiny tip transfers heat; a dull oxidised one doesn't, which is the reason most first attempts feel impossible.
3. Push the header pins through from the underside, board sitting flat.
4. **Heat the pad and the pin together for ~2 seconds, then feed solder into the joint** — not onto the iron. The molten solder should flow and form a small shiny cone.
5. Off in about 3 seconds total. Lingering damages pads.

A good joint is a **shiny cone**. A dull grey blob is a cold joint — it may not conduct. Reheat it and add a touch of solder.

Ventilate the room. Don't breathe the smoke.

✅ **PASS:** every pin has a shiny cone, no two adjacent pins are bridged by a blob. Check with the multimeter on **continuity** — probe two neighbouring pins; it should **not** beep.

---

## Step 11 — I2C scan

**Proves:** the ESP32 can actually talk to the PCA9685. Before any servo power goes near it.

**Power off. Do NOT connect the wall supply to the PCA9685 yet.**

| ESP32 | PCA9685 |
|---|---|
| 3.3 V | VCC |
| GND | GND |
| GPIO 21 | SDA |
| GPIO 22 | SCL |

I2C is two shared wires — SDA (data) and SCL (clock) — with every chip on them having an address. The PCA9685 answers to `0x40`, the MPU6050 to `0x68`, which is how they'll coexist on the same two pins in Stage 2.

Upload `Arm/stage0/06_i2c_scanner/06_i2c_scanner.ino`.

✅ **PASS:** Serial Monitor prints `device found at 0x40  <- PCA9685 servo driver`.

**Nothing found?** This is a wiring or power problem, **never** a code problem. In order of likelihood: SDA/SCL swapped → VCC or GND not really connected → a dead jumper wire (continuity-test it) → a cold solder joint.

That certainty is exactly why this tool is worth having. It cuts the search space in half instantly.

---

## Step 12 — Two servos on the driver 🎉 *Stage 0 complete*

**Power off.**

1. **Multimeter on the supply terminals one more time.** Confirm polarity. Reversed 5 V into the V+ terminal kills the board instantly, and you only have one.
2. Wall supply **+** → PCA9685 **V+** screw terminal. Wall supply **–** → PCA9685 **GND** screw terminal.
3. **Optional but recommended:** a 470–1000 µF capacitor across V+ and GND, physically close to the board. It absorbs the current spike when servos start moving. ⚠️ **The stripe on the capacitor marks the NEGATIVE leg.** Backwards electrolytic capacitors burst audibly.
4. Plug two SG90s into channel headers **0** and **1**. **The brown wire goes to the row marked GND** (nearest the board edge). ⚠️ Getting this backwards swaps ground and signal, which sends the servo's entire motor current — hundreds of milliamps — through a pin rated for about 25 mA. That destroys the channel, permanently. Read the silkscreen every time.
5. Upload `Arm/stage0/07_pca9685_two_servos/07_pca9685_two_servos.ino`, then power up.

✅ **PASS:** both servos sweep simultaneously in opposite directions.

If the Serial Monitor prints `PCA9685 did not respond`, the sketch is telling you the chip isn't on the I2C bus — go back to Step 11 rather than debugging this sketch.

**Stage 0 is done.** You've proven the toolchain, the debugging channel, the power architecture, common ground, analog sensing, I2C, and multi-servo control. Every remaining stage builds on exactly these.

> 📓 **Log it properly**, with photos and a video. Stage 1 planning starts when the flex sensors land Aug 3–5.

---

## Quick failure lookup

| Symptom | Most likely cause |
|---|---|
| No port in `ls /dev/cu.*` | Charge-only USB cable, then driver |
| Upload fails at "Connecting…" | Hold BOOT during upload; wrong port selected |
| Serial Monitor gibberish | Baud isn't 115200 |
| ESP32 resets when a servo moves | Servo drawing from the ESP32, or no capacitor on the rail |
| Servo buzzes / gets hot | Commanded past its mechanical limit — **cut power** |
| Everything twitchy and nonsensical | Grounds not tied together |
| Sensor works until the radio turns on | Sensor on an ADC2 pin — move to GPIO 32–39 |
| I2C scanner finds nothing | Wiring or power, not code |
| Readings jump a few counts | Normal ADC noise — that's what the filter is for |

---

## Habits worth building now

- **Change one thing at a time.** Two changes plus a new bug teaches you nothing.
- **Photograph working wiring before you take it apart.**
- **Log every session** — date, what you built, what broke, what fixed it. This is what makes the writeup good and the resume line real.
- **Power off before rewiring.** Every time.
