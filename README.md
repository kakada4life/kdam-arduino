<div align="center">

# KDAM Boards for Arduino

**Use your KDAM development board in the Arduino IDE.**<br>
Write `A0`, `D1`, `SDA`, `TX1`... just like it says on the board. You never need to look up GPIO numbers.

[![Compile examples](https://github.com/kakada4life/kdam-arduino/actions/workflows/ci.yml/badge.svg)](https://github.com/kakada4life/kdam-arduino/actions/workflows/ci.yml)
[![Latest release](https://img.shields.io/github/v/release/kakada4life/kdam-arduino?label=release&color=orange)](https://github.com/kakada4life/kdam-arduino/releases/latest)
[![Arduino IDE 2](https://img.shields.io/badge/Arduino%20IDE-2.x-00979D?logo=arduino&logoColor=white)](https://www.arduino.cc/en/software)
[![ESP32 core](https://img.shields.io/badge/core-esp32%20by%20Espressif-E7352C?logo=espressif&logoColor=white)](https://github.com/espressif/arduino-esp32)
[![License: MIT](https://img.shields.io/badge/license-MIT-blue.svg)](LICENSE)

[Install](#1-install-one-time-only) · [First sketch](#2-your-first-sketch) · [Pinout](#3-pinout-kdam-esp32-s3) · [Library](#4-the-kdam-library) · [Help](#7-help-something-does-not-work)

<img src="docs/pin-names.svg" alt="KDAM ESP32-S3 pin names: A0-A7, D1-D10, SPI1, I2C1, UART and on-board LED/BOOT, with their GPIO numbers" width="100%">

</div>

| Board | Chip | Memory | Status |
|---|---|---|---|
| **KDAM ESP32-S3** | ESP32-S3-WROOM-1 N16R8 | 16 MB flash, 8 MB PSRAM | ✅ supported |
| *KDAM ESP32-C3* | *ESP32-C3* | | 🚧 coming soon |

> **Coming from KRAB?** The boards were renamed from KRAB to KDAM in v2.0.0.
> Remove **KRAB Development** in the Boards Manager and the **Krab** library, then
> follow the steps below with the new URL. In your sketches change
> `#include <Krab.h>` to `#include <Kdam.h>` and `Krab.` to `Kdam.`.

---

## 1. Install (one time only)

You need the **Arduino IDE 2** (free, from arduino.cc).

### Step 1: Install the ESP32 boards from Espressif ⚠️ do this first!

KDAM boards are built on top of Espressif's ESP32 package, so you need it too.

1. Open **File → Preferences** (on a Mac: **Arduino IDE → Settings**).
2. Find the box **Additional boards manager URLs**.
3. Paste this link in the box:
   ```
   https://espressif.github.io/arduino-esp32/package_esp32_index.json
   ```
4. Click **OK**.
5. Open **Tools → Board → Boards Manager...**
6. Type **esp32** in the search box.
7. Find **esp32 by Espressif Systems** and click **INSTALL**. (It is big. Wait until it finishes.)

### Step 2: Install KDAM Boards

1. Open **File → Preferences** again.
2. Click the small button next to **Additional boards manager URLs**.
   You now have a list with one link in it.
3. Add this link on a **new line** (keep the Espressif one!):
   ```
   https://raw.githubusercontent.com/kakada4life/kdam-arduino/main/package_kdam_index.json
   ```
4. Click **OK**, then **OK** again.
5. Open **Tools → Board → Boards Manager...**
6. Type **KDAM** in the search box.
7. Find **KDAM Development** and click **INSTALL**.

### Step 3: Install the Kdam library

The library gives you the easy names `I2C1`, `SPI1`, `UART1` and `Kdam.led()`.

* **From the Library Manager:** open **Tools → Manage Libraries...**, search **Kdam**, click **INSTALL**.
* **Or from a zip file:** download `Kdam-x.y.z.zip` from the
  [Releases page](https://github.com/kakada4life/kdam-arduino/releases),
  then use **Sketch → Include Library → Add .ZIP Library...**

### Step 4: Pick your board

**Tools → Board → KDAM Development → KDAM ESP32-S3**

Plug in the board with a USB-C cable and pick it in **Tools → Port**.

That's it! 🎉 Try **File → Examples → Kdam → Blink** and click **Upload** (→).
You do **not** need to press the BOOT button to upload.

---

## 2. Your first sketch

```cpp
#include <Kdam.h>

void setup() {
}

void loop() {
  Kdam.led(true);   // LED on
  delay(500);
  Kdam.led(false);  // LED off
  delay(500);
}
```

---

## 3. Pinout: KDAM ESP32-S3

Use the name in the first column in your code.

### Analog pins (read a voltage, 0 ... 4095)

| Name on board | Use in code | GPIO |
|---|---|---|
| A0 | `analogRead(A0)` | 1 |
| A1 | `analogRead(A1)` | 2 |
| A2 | `analogRead(A2)` | 3 |
| A3 | `analogRead(A3)` | 4 |
| A4 | `analogRead(A4)` | 5 |
| A5 | `analogRead(A5)` | 6 |
| A6 | `analogRead(A6)` | 7 |
| A7 | `analogRead(A7)` | 8 |

All analog pins still work when Wi-Fi is on. 
Analog pins can also be used as normal digital pins.

### Digital pins (on / off)

| Name on board | Use in code | GPIO | Note |
|---|---|---|---|
| D1 | `D1` | 21 | |
| D2 | `D2` | 38 | |
| D3 | `D3` | 39 | |
| D4 | `D4` | 40 | |
| D5 | `D5` | 41 | |
| D6 | `D6` | 42 | |
| D7 | `D7` | 47 | |
| D8 | `D8` | 48 | the built-in LED is on this pin |
| D9 | `D9` | 9 | |
| D10 | `D10` | 10 | |

### SPI1 (displays, SD cards, ...)

| Name on board | Use in code | GPIO |
|---|---|---|
| MOSI | `MOSI` | 11 |
| SCLK | `SCLK` (or `SCK`) | 12 |
| MISO | `MISO` | 13 |
| CS | `CS` (or `SS`) | 14 |

### I2C1 (sensors, small OLED screens, ...)

| Name on board | Use in code | GPIO |
|---|---|---|
| SDA | `SDA` | 15 |
| SCL | `SCL` | 16 |

### Serial ports (UART)

| Name on board | Use in code | GPIO | Port |
|---|---|---|---|
| TX0 | `TX0` (or `TX`) | 43 | `Serial0` |
| RX0 | `RX0` (or `RX`) | 44 | `Serial0` |
| TX1 | `TX1` | 17 | `UART1` (same as `Serial1`) |
| RX1 | `RX1` | 18 | `UART1` (same as `Serial1`) |

`Serial` is the USB cable to your computer (use it with the Serial Monitor).

### Other

| Thing | Use in code | GPIO | Note |
|---|---|---|---|
| LED | `Kdam.led(true)` / `LED_BUILTIN` | 48 | on when HIGH |
| BOOT button | `BOOT_BUTTON` | 0 | reads `LOW` when pressed |
| RESET button | | EN | restarts the board |

**Not on the pin headers** (used inside the board): GPIO 19 and 20 (USB),
35, 36 and 37 (PSRAM memory), 45 and 46.

---

## 4. The Kdam library

```cpp
#include <Kdam.h>

I2C1.begin();                      // I2C on SDA / SCL
SPI1.begin();                      // SPI on MOSI / SCLK / MISO / CS
UART1.begin(115200);               // serial port on TX1 / RX1

I2C2.begin(sda, scl);              // a 2nd I2C, on any two pins you pick
SPI2.begin(sclk, miso, mosi, cs);  // a 2nd SPI, on any four pins you pick

Kdam.led(true);                    // LED on
Kdam.led(false);                   // LED off
Kdam.ledToggle();                  // LED flips
Kdam.name();                       // "KDAM ESP32-S3"
```

These are **just new names for the normal Arduino things**:

| Kdam name | Same as |
|---|---|
| `I2C1` | `Wire` |
| `I2C2` | `Wire1` |
| `SPI1` | `SPI` |
| `SPI2` | a second `SPIClass` (the chip's other SPI bus) |
| `UART1` | `Serial1` |

So every Arduino library and tutorial that uses `Wire`, `SPI` or `Serial1`
still works, and talks to the same pins.

Example for a second I2C bus on pins D1 and D2:

```cpp
I2C2.begin(D1, D2);   // SDA = D1, SCL = D2
```

### Examples

Find them in **File → Examples → Kdam**:

| Example | What it does | Wiring |
|---|---|---|
| Blink | flashes the LED | none |
| AnalogRead | shows the voltage on A0 | potentiometer on A0 |
| I2CScanner | finds I2C devices on I2C1 | sensor on SDA / SCL |
| SPILoopback | tests SPI1 | one wire from MOSI to MISO |
| UART1Echo | talks to another serial device | TX1 / RX1 |
| WiFiScan | lists Wi-Fi networks nearby | none |
| PS3Controller | reads a wireless PS2/PS3 receiver: buttons, sticks and vibration (hold L2 / R2) | receiver DAT/CMD/CS/CLK on MISO/MOSI/CS/SCLK, 10k pull-up on DAT, VCC on 3.3V |

---

## 5. Same names on every KDAM board

Every KDAM board uses **the same names** for its pins: `A0`, `D1`, `SDA`,
`MOSI`, `TX1`, ... The GPIO numbers behind the names can be different on each
board, but you don't have to care: when you pick a board in **Tools → Board**,
the Arduino IDE uses the right numbers for that board.

This means: **a sketch you wrote for one KDAM board also works on another
KDAM board**, as long as the new board has the pins your sketch uses.
Just pick the new board and upload again.

What if the new board does **not** have a pin you used? Then the IDE stops
and tells you, in plain words, before anything is uploaded:

```
error: static assertion failed: KDAM ESP32-C3 has no A6 -- this pin is not on this board. Look at the pinout in the README.
```

Change your sketch to use a pin that the board has, and upload again.
(For example, `D0` gives this error on the KDAM ESP32-S3, because its digital
pins start at `D1`.)

---

## 6. Board settings (Tools menu)

The defaults are already right for the KDAM ESP32-S3. You normally don't need
to change anything.

| Setting | Default |
|---|---|
| USB CDC On Boot | Enabled (so `Serial` uses the USB cable) |
| USB Mode | Hardware CDC and JTAG |
| PSRAM | OPI PSRAM |
| Flash Mode | QIO 80MHz |
| Flash Size | 16MB |
| Partition Scheme | 16MB with large app (6.25MB APP with OTA / 3.4MB SPIFFS) |
| Upload Mode | UART0 / Hardware CDC |

---

## 7. Help! Something does not work

* **"missing platform release esp32:esp32 referenced by board kdam:esp32:kdam_esp32s3"**:
  Espressif's ESP32 package is not installed. Do Step 1, then try again.
* **No port in Tools → Port**: try another USB cable (some cables only
  charge and cannot send data).
* **Upload fails**: hold **BOOT**, press and release **RESET**, then release
  **BOOT**. Now upload again. After that, uploads work without buttons again.
* **The Serial Monitor shows nothing**: set it to **115200 baud** and check that
  **Tools → USB CDC On Boot** is **Enabled**.

---

## For makers of KDAM: how this repo works

```
kdam-arduino/
├── package_kdam_index.json      Boards Manager index (the URL users paste)
├── package_krab_index.json      old index from before the rename (v1.0.0), kept so old installs keep working
├── platform/                    the board package (zipped for each release)
│   ├── boards.txt               one block per board
│   ├── platform.txt             only a few lines; everything else comes from esp32:esp32
│   └── variants/
│       ├── kdam_common/kdam_board.h      "<board> has no <pin>" helper
│       └── kdam_esp32s3/pins_arduino.h   the S3 pin map
├── library/                     the "Kdam" Arduino library + examples
├── tools/
│   ├── build_release.py         builds the zips, updates checksum/size in the index
│   └── compile_examples.sh      compiles every example for a board
└── .github/workflows/
    ├── ci.yml                   compiles all examples on every push
    └── release.yml              on tag v1.2.3: zips, GitHub Release, index update
```

### No own core

The boards reuse Espressif's arduino-esp32 core. In `boards.txt`:

```
kdam_esp32s3.build.core=esp32:esp32          # core from Espressif
kdam_esp32s3.upload.tool=esp32:esptool_py     # upload tool from Espressif
kdam_esp32s3.build.variant=kdam_esp32s3       # pin map from KDAM
```

and in `platform.txt`:

```
runtime.use_core_platform_path_for_runtime_platform_path=true
```

so that Espressif's build recipes find their partition tables and tools inside
the esp32 package.

### Make a release

```
git tag v1.0.1
git push origin v1.0.1
```

GitHub Actions then builds `kdam-esp32-1.0.1.zip` and `Kdam-1.0.1.zip`,
installs them through a test Boards Manager index, compiles every example,
creates the GitHub Release and adds version 1.0.1 (URL, SHA-256 checksum,
size) to `package_kdam_index.json` on the main branch.

To build locally: `python3 tools/build_release.py 1.0.1 --repo kakada4life/kdam-arduino`

### Add a new board (for example KDAM ESP32-C3)

1. In `platform/boards.txt`, copy the whole `kdam_esp32s3` block, rename every
   `kdam_esp32s3.` to `kdam_esp32c3.`, and change `name`, `build.mcu`,
   `build.target`, `build.board`, `build.variant` and the menus (copy them from
   Espressif's `esp32c3` entry).
2. Create `platform/variants/kdam_esp32c3/pins_arduino.h`. Copy the S3 one,
   set `KDAM_BOARD_NAME "KDAM ESP32-C3"` and the GPIO numbers.
3. For every standard KDAM name the board does **not** have, add a line like
   ```cpp
   #define A6 KDAM_PIN_MISSING(A6)
   ```
   so sketches that use it get a clear error. (`I2C2` and `SPI2` are handled
   automatically by the library when the chip does not have them.)
4. Add the board to the table at the top of this README and to `ci.yml`.

### Getting the library into the Library Manager

The Arduino Library Manager wants `library.properties` at the **root** of a
repository. Copy the `library/` folder into its own repo (for example
`kakada4life/Kdam`), tag a release, and submit it at
https://github.com/arduino/library-registry. Until then, users install the
`Kdam-x.y.z.zip` from the Releases page.

---

## License

[MIT](LICENSE). The ESP32 core, compiler and upload tools come from
[Espressif's arduino-esp32](https://github.com/espressif/arduino-esp32) and keep their own licenses.
