<div align="center">

```
██████╗ ███████╗████████╗██████╗  ██████╗ ███████╗███████╗██████╗ ██████╗ ██████╗ 
██╔══██╗██╔════╝╚══██╔══╝██╔══██╗██╔═══██╗██╔════╝██╔════╝██╔══██╗╚════██╗╚════██╗
██████╔╝█████╗     ██║   ██████╔╝██║   ██║█████╗  ███████╗██████╔╝ █████╔╝ █████╔╝
██╔══██╗██╔══╝     ██║   ██╔══██╗██║   ██║██╔══╝  ╚════██║██╔═══╝ ██╔═══╝ ╚═══██╗
██║  ██║███████╗   ██║   ██║  ██║╚██████╔╝███████╗███████║██║     ███████╗██████╔╝
╚═╝  ╚═╝╚══════╝   ╚═╝   ╚═╝  ╚═╝ ╚═════╝ ╚══════╝╚══════╝╚═╝     ╚══════╝╚═════╝ 
```

### 〔 BLE GAMEPAD FIRMWARE 〕 `v2.0`

*Turn your ESP32 into a wireless retro gamepad — no drivers, no dongles, pure hardware.*

---

[![Platform](https://img.shields.io/badge/Platform-ESP32-E7352C?style=for-the-badge&logo=espressif&logoColor=white)](https://www.espressif.com/)
[![BLE](https://img.shields.io/badge/Protocol-BLE%205.0-00ADB5?style=for-the-badge&logo=bluetooth&logoColor=white)](https://en.wikipedia.org/wiki/Bluetooth_Low_Energy)
[![Arduino](https://img.shields.io/badge/Arduino-IDE%202.x-00979D?style=for-the-badge&logo=arduino&logoColor=white)](https://www.arduino.cc/)
[![License](https://img.shields.io/badge/License-MIT-A8FF3E?style=for-the-badge)](LICENSE)
[![Made by](https://img.shields.io/badge/Made%20by-fidhul__official-FF6B6B?style=for-the-badge&logo=github&logoColor=white)](https://github.com/fidhul-official)

</div>

---

## ◈ What Is This?

**RetroESP32** converts any standard ESP32 development board into a **wireless Bluetooth Low Energy gamepad** using its built-in capacitive touch pins as button inputs. The device advertises itself as an **Xbox 360 HID controller** — Windows, Android, Linux, macOS and RetroPie all recognise it instantly with zero driver installation.

> **The whole controller is just wires soldered to touch pins.** No buttons needed — your fingers are the switches.

---

## ◈ Feature Highlights

| Feature | Details |
|:--------|:--------|
| 🎮 **8 capacitive touch inputs** | Up / Down / Left / Right / A / B / X / Y |
| 🕹️ **Hat-switch D-pad** | Full 8-direction support including diagonals |
| ⚡ **1 physical button** | Short press → SELECT · Long press (600 ms) → START |
| 💡 **Smart LED feedback** | 5 distinct visual modes (see LED guide below) |
| 🔋 **Low power BLE** | NimBLE stack — minimal memory, faster reconnection |
| 🖥️ **Zero-driver Windows** | Uses Xbox 360 VID/PID `0x045E / 0x028E` |
| 📡 **Auto-reconnect** | Remembers paired host, reconnects on power-on |
| ⚙️ **125 Hz polling** | 8 ms loop delay with 12 ms software debounce |

---

## ◈ Hardware

### What You Need

```
┌─────────────────────────────────────────────────────────┐
│  · ESP32 Dev Board       (ESP-WROOM-32 recommended)     │
│  · USB cable             (for flashing only)            │
│  · 8× wire / foil pads   (touch inputs)                 │
│  · 1× tactile button     (START / SELECT)               │
│  · LED on GPIO 2         (built-in, no extra needed)    │
│  · Power bank / USB      (for standalone use)           │
└─────────────────────────────────────────────────────────┘
```

### Pin Map

```
 ╔════════════════════════════════════════════════════╗
 ║             ESP32  PIN ASSIGNMENT                  ║
 ╠══════════════╦════════════╦═══════════════════════╣
 ║  Function    ║  Touch ID  ║  GPIO                 ║
 ╠══════════════╬════════════╬═══════════════════════╣
 ║  D-Pad UP    ║  T0        ║  GPIO 4               ║
 ║  D-Pad DOWN  ║  T3        ║  GPIO 15              ║
 ║  D-Pad LEFT  ║  T9        ║  GPIO 32              ║
 ║  D-Pad RIGHT ║  T8        ║  GPIO 33              ║
 ║  Button A    ║  T5        ║  GPIO 12              ║
 ║  Button B    ║  T7        ║  GPIO 27              ║
 ║  Button X    ║  T6        ║  GPIO 14              ║
 ║  Button Y    ║  T4        ║  GPIO 13              ║
 ╠══════════════╬════════════╬═══════════════════════╣
 ║  START/SEL   ║  —         ║  GPIO 19  (PULLUP)    ║
 ║  Status LED  ║  —         ║  GPIO 2   (built-in)  ║
 ╚══════════════╩════════════╩═══════════════════════╝
```

> ⚠️ **Use only touch-capable GPIOs (T0–T9) for capacitive inputs.** Regular GPIOs will not work as touch sensors.

---

## ◈ Installation

### Step 1 — Install Arduino IDE 2.x

Download from **[arduino.cc/en/software](https://www.arduino.cc/en/software)**

---

### Step 2 — Add ESP32 Board Support

1. Open `File → Preferences`
2. Paste this URL into **Additional Boards Manager URLs:**

```
https://raw.githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json
```

3. Go to `Tools → Board → Boards Manager`
4. Search **esp32** by Espressif Systems
5. Install version **2.x** ← ⚠️ Do NOT use 3.x

---

### Step 3 — Install Libraries

Go to `Sketch → Include Library → Manage Libraries` and install both:

| Library | Author | Search term |
|:--------|:-------|:-----------|
| `ESP32-BLE-Gamepad` | lemmingDev | `BLE Gamepad` |
| `NimBLE-Arduino` | h2zero | `NimBLE` |

---

### Step 4 — Board Settings

`Tools → Board → esp32 → ESP32 Dev Module`, then configure:

```
Upload Speed         →  921600
CPU Frequency        →  240 MHz (WiFi/BT)
Flash Mode           →  QIO
Flash Size           →  4 MB (32 Mb)
Partition Scheme     →  Default 4MB with spiffs
Bluetooth Stack      →  NimBLE   ← CRITICAL
```

---

### Step 5 — Upload

1. Plug in your ESP32 via USB
2. Select the correct port under `Tools → Port`
3. Click **Upload** (or `Ctrl + U`)

> 💡 If upload hangs at `Connecting…` — hold the **BOOT** button on the ESP32 for 2–3 seconds while the IDE connects, then release.

**Successful upload looks like:**

```
Hash of data verified.
Leaving...
Hard resetting via RTS pin...
```

✅ The LED will start **fast blinking** — advertising and ready to pair.

---

## ◈ Pairing

1. Open Bluetooth settings on your host device
2. Scan for `RetroESP32`
3. Select it — no PIN required
4. LED blinks **3 times** to confirm connection ✓

| Platform | Behaviour |
|:---------|:----------|
| **Windows 10/11** | Detected as Xbox 360 controller instantly, no drivers |
| **Android** | Works with RetroArch, Lemuroid, and most emulators |
| **Linux** | Detected via BlueZ — test with `jstest` or `evtest` |
| **macOS** | Works as generic gamepad in Steam and controller apps |
| **RetroPie** | Pairs via BlueZ, configure in EmulationStation |

---

## ◈ LED Status Guide

```
  ●  FAST BLINK  (200 ms)  →  Advertising — waiting to pair
  ●  SLOW PULSE (1200 ms)  →  Connected, idle
  ●  SOLID ON              →  Button held
  ●  ● ●  DOUBLE BLINK     →  START triggered
  ●  ● ● ●  TRIPLE BLINK   →  SELECT triggered
  ↑  on connect            →  3 quick blinks = just connected
```

---

## ◈ How It Works

<details>
<summary><b>🔧 Click to expand — Firmware Architecture</b></summary>

### LedController — Non-blocking LED

Avoids `delay()` entirely. Uses `millis()` timestamp comparison to drive all LED modes. The `triggerBlink(n)` function schedules `n` on/off cycles at 80 ms per half-cycle. Priority order: blink sequence → button held → disconnect flash → idle pulse.

### Button Debounce

Every input is wrapped in a `Button` struct. The confirmed `state` only changes after the raw signal has been **stable for 12 ms** — eliminating bounce from both capacitive touch and mechanical switches.

### Touch Calibration

| Condition | Typical Raw Value |
|:----------|:-----------------|
| Idle (nothing touching) | 60 – 90 |
| Active (finger on pad) | 5 – 25 |
| Default threshold | **40** |

To calibrate: temporarily add `Serial.println(touchRead(T0));` in your loop, observe values at 115200 baud, and set `TOUCH_THRESHOLD` midway between idle and active.

### START / SELECT State Machine

One physical pin handles two logical buttons by measuring hold duration:

```
Press  ──────────────────────►  Release (< 600 ms)  →  SELECT
Press  ──────────────────────────────────►  600 ms   →  START fires
```

Three state variables: `ssHeld`, `ssTime`, `ssSent` — guard ensures only one fires per press cycle.

### BLE Configuration

```cpp
#define USE_NIMBLE                          // NimBLE backend
config.setAutoReport(false);              // Manual sendReport() for timing
config.setButtonCount(6);                 // A B X Y START SELECT
config.setHatSwitchCount(1);             // D-pad as HAT switch
config.setVid(0x045E);                   // Microsoft / Xbox VID
config.setPid(0x028E);                   // Xbox 360 controller PID
```

The Xbox 360 VID/PID triggers Windows' built-in gamepad driver automatically.

</details>

---

## ◈ Customisation

<details>
<summary><b>⚙️ Click to expand — Tunable constants</b></summary>

```cpp
#define TOUCH_THRESHOLD  40    // Lower = less sensitive · Higher = more sensitive
#define LONG_PRESS_MS    600   // ms before START fires instead of SELECT
#define LOOP_DELAY_MS    8     // Main loop delay — lower = faster poll, more power
#define DEBOUNCE_MS      12    // Debounce window in ms (min: 5)
```

**Change device name:**
```cpp
BleGamepad bleGamepad("RetroESP32", "fidhul_official", 100);
//                     ^ BT name    ^ manufacturer      ^ battery %
```

**Add analog sticks:**
```cpp
config.setWhichAxes(true, true, false, false, false, false, false, false);
// then in loop():
bleGamepad.setX(map(analogRead(JOY_X), 0, 4095, 0, 32767));
bleGamepad.setY(map(analogRead(JOY_Y), 0, 4095, 0, 32767));
```

</details>

---

## ◈ Troubleshooting

<details>
<summary><b>🛠️ Click to expand — Common issues</b></summary>

| Problem | Fix |
|:--------|:----|
| Upload hangs at `Connecting…` | Hold **BOOT** button on ESP32 while uploading |
| COM port missing | Install CP2102 (Silabs) or CH340 (WCH) USB-UART driver |
| BLE device not found | Ensure LED is fast-blinking. On Android ≤11, grant Location permission |
| Phantom touch presses | Lower `TOUCH_THRESHOLD`. Shorten pad wires. Move away from power supplies |
| Inputs too sluggish | Raise `TOUCH_THRESHOLD`. Reduce `DEBOUNCE_MS` |
| START/SELECT misfiring | Adjust `LONG_PRESS_MS` (400 = shorter, 800 = longer) |
| Frequent disconnects | Shorten BLE range. Check USB power quality |
| All inputs stuck pressed | `TOUCH_THRESHOLD` too high — reduce to 30 or below |
| Compile error | Confirm ESP32 core is **2.x**, not 3.x. Confirm both libraries installed |
| LED not blinking | Verify `LED_PIN 2` matches your board's built-in LED GPIO |

</details>

---

## ◈ Dependencies

| Package | Version | Link |
|:--------|:--------|:-----|
| ESP32-BLE-Gamepad | 0.5.x+ | [github.com/lemmingDev/ESP32-BLE-Gamepad](https://github.com/lemmingDev/ESP32-BLE-Gamepad) |
| NimBLE-Arduino | latest | [github.com/h2zero/NimBLE-Arduino](https://github.com/h2zero/NimBLE-Arduino) |
| arduino-esp32 | **2.x only** | [github.com/espressif/arduino-esp32](https://github.com/espressif/arduino-esp32) |

---

## ◈ License

```
MIT License — free to use, modify, and distribute.
Keep the credits intact. That's it.
```

---

<div align="center">

```
built with solder and stubbornness
```

**[fidhul_official](https://github.com/fidhul-official)** · Zorift

</div>
