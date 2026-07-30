# Development Environment

**Machine:** MacBook Pro, Apple Silicon, macOS
**Status as of July 28, 2026:** ✅ complete — nothing left to install until hardware arrives.

---

## Installed and verified

### Arduino IDE
**2.3.10-arm64** ✅

### Board package
| Package | Version | Status |
|---|---|---|
| esp32 by Espressif Systems | 3.3.11 | ✅ installed |

Board to select when a device is connected: **ESP32 Dev Module**.

### Libraries
| Library | Version | Purpose |
|---|---|---|
| ESP32Servo (Kevin Harrington, John K. Bennett) | 3.2.1 | ✅ direct servo control |
| Adafruit PWM Servo Driver Library | 3.0.3 | ✅ PCA9685 |
| Adafruit MPU6050 | 2.2.9 | ✅ IMU |
| Adafruit Unified Sensor | 1.1.15 | ✅ dependency |
| Adafruit BusIO | 1.17.4 | ✅ dependency |
| Adafruit GFX | 1.12.6 | incidental — OLED, unused, harmless |
| Adafruit SSD1306 | 2.5.17 | incidental — OLED, unused, harmless |

**Note: ESP-NOW needs no library.** It's built into the esp32 board package, so the wireless stage is already covered.

### USB serial driver
**Silicon Labs CP210x VCP Driver 6.0.3** ✅ installed and approved.

---

## Driver install — what happened, for future reference

The Silicon Labs installer **hung on the "Installing new driver…" step for over 80 minutes.** It was not actually working.

**Root cause:** the driver had already installed successfully, but macOS was holding it pending manual user approval. `systemextensionsctl list` showed:

```
com.silabs.cp210x (6.0.3/1)   [activated waiting for user]
```

**Fix:** System Settings → General → **Login Items & Extensions → Driver Extensions** → toggle Silicon Labs on. (A reboot may also be required for the state to flip.)

**Lessons for next time:**
- `[activated waiting for user]` means *approve it in Settings*, not *wait longer*.
- The "Background Items Added / Silicon Laboratories Inc" notification means macOS accepted the extension — the installer UI just wedges afterward.
- If a reinstall is ever needed, run `uninstaller.sh` from the disk image first, reboot, then install fresh.

---

## Verification commands

**Check the driver extension state:**
```bash
systemextensionsctl list
```
Want: asterisks in the enabled and active columns, state `[activated enabled]`.

**Check for a connected board (once hardware arrives):**
```bash
ls /dev/cu.*
```
Want: `cu.SLAB_USBtoUART` or `cu.usbserial-XXXX`.

This is the **only test that actually matters.** Everything else is preparation.

---

## Not installed — only if needed

**CH340 / CH34x driver by WCH** — the *other* USB-serial bridge chip used on some ESP32 boards.
- Search: `CH34xSER_MAC` or `CH341SER_MAC`, from wch-ic.com → Downloads → USB drivers. Sparkfun mirrors it with a decent guide.
- **Probably unnecessary:** ELEGOO boards typically use the CP2102 (already installed), and macOS has shipped built-in CH34x support since ~Big Sur.
- **Trigger to install:** plug in a board, run `ls /dev/cu.*`, and see nothing. Not before.

---

## Verified against real hardware — July 30, 2026

Everything above was confirmed working. Two additional findings:

**Two serial ports appear for one board.** macOS ships its own CP210x driver *and* the Silicon Labs one installed on July 28, so both create a device node for the same chip:

- `/dev/cu.usbserial-0001` — Apple's built-in driver
- `/dev/cu.SLAB_USBtoUART` — Silicon Labs

Harmless. Either port works; both vanish together when the board is unplugged, which is how you confirm they're the same device. Not worth uninstalling anything.

**Board settings that worked:** Board = *ESP32 Dev Module*, port = either of the above, upload speed left at default (921600). No BOOT-button holding was needed on a healthy board — auto-reset via RTS works fine.

**Board #1 is dead.** Never accepted an upload: `Failed to connect to ESP32: No serial data received`, on both ports, with BOOT held, and with manual download mode (hold BOOT → tap EN → release BOOT). Not a hub, not power. Its USB bridge enumerates, so the fault is downstream of the CP2102. Boards #2 and #3 flash cleanly. See LOG.md 2026-07-30.

---

## To do

- [ ] Install **PrusaSlicer**, load the *Original Prusa MK4 Input Shaper, 0.4 nozzle* profile with PLA. Practice slicing test models.
- [ ] Create the GitHub repo: `stage0/` (exists locally, ready to push), `stage1_glove/`, `stage1_arm/`, `README.md`, `LOG.md`.
- [x] ~~Clear a desk zone that can stay wired up for weeks.~~ Done — breadboard rig left assembled.
- [ ] Skim an Espressif ESP-NOW tutorial so Stage 1's wireless half isn't a black box. **MAC addresses already captured** — see LOG.md; esptool prints them on every upload, so `03_mac_address.ino` isn't needed.
