# FiberPunk Sentry Pro — Prusa Connect camera firmware

This branch is a port of [Prusa Firmware ESP32-Cam](https://github.com/prusa3d/Prusa-Firmware-ESP32-Cam) **v1.1.4** for the **FiberPunk Sentry Pro**. After flashing, the camera can send photos to Prusa Connect the same way as a supported ESP32-CAM board.

This project is **not affiliated with Prusa Research or FiberPunk**. It is a community port. Use it at your own risk.

The ready-made files are on the [v1.1.4-sentry.1 release](https://github.com/kawel/Prusa-Firmware-ESP32-Cam/releases/tag/v1.1.4-sentry.1):

| File | Use |
|------|-----|
| `FIBERPUNK_SENTRY_PRO.merged.bin` | Full 4 MB image. Flash at address **0x0**. Use this for the first install. |
| `FIBERPUNK_SENTRY_PRO.app.bin` | Application only. Upload from the camera web page, or flash at **0x10000**. |
| `SHA256SUMS.txt` | Checksums for the two `.bin` files. |

SHA-256:

```
6478d4a89e3235a9ae29deb58f40570bb9e5eaada60b4996382f462dbcc416e9  FIBERPUNK_SENTRY_PRO.merged.bin
fc9a1ba68741808306db90312d42cd8f103d09a49680109fd81a7b18a0b1637f  FIBERPUNK_SENTRY_PRO.app.bin
```

These binaries were built from this port and verified on a real Sentry Pro on 2026-12-29 (boot log OK, photos uploaded to Prusa Connect).

---

## Before you start

You need:

- FiberPunk Sentry Pro
- USB cable that carries data (not charge-only)
- A computer (Windows, macOS, or Linux)
- Chrome or Edge if you flash in the browser

The Sentry has a **CH340** USB-serial chip. If the computer does not show a serial port, install the CH340 driver from the chip vendor, then unplug and plug the camera again.

**Boot switch**

- **Download / flash mode:** move the boot switch to the **left**, then press reset or unplug and plug USB.
- **Normal mode:** move the switch back to the **right**, then power-cycle (unplug USB and plug it in again).

On Windows the port is usually `COM3`, `COM4`, and so on. On Linux it is often `/dev/ttyUSB0`. On macOS it is often `/dev/cu.usbserial-…`. Replace `COMx` in the commands below with your port.

---

## Step 0 — Back up the factory firmware

Do this **before** the first flash. The backup lets you put the original Sentry firmware back later.

1. Install [esptool](https://docs.espressif.com/projects/esptool/).
2. Put the camera in download mode (boot switch left, then reset or replug USB).
3. Read the whole 4 MB flash:

```bash
esptool --port COMx read-flash 0 0x400000 sentry_factory_backup.bin
```

Keep `sentry_factory_backup.bin` in a safe place.

**Restore the factory firmware**

1. Put the camera in download mode again.
2. Write the backup:

```bash
esptool --chip esp32 --port COMx write-flash 0x0 sentry_factory_backup.bin
```

3. Move the boot switch to the right and power-cycle.

---

## Flash in the browser (easiest)

1. Download `FIBERPUNK_SENTRY_PRO.merged.bin` from the release.
2. Put the camera in download mode (boot switch left, then reset or replug USB).
3. Open [https://espressif.github.io/esptool-js/](https://espressif.github.io/esptool-js/) in Chrome or Edge.
4. Click **Connect** and choose the Sentry serial port.
5. Add the merged file. Set the flash address to **0x0**.
6. Click **Program** and wait until it finishes.
7. Move the boot switch to the **right** and power-cycle.

Flashing the merged image **erases all camera settings**. You will set up Wi-Fi and the Prusa Connect token again.

---

## Flash with esptool (command line)

Put the camera in download mode, then:

```bash
esptool --chip esp32 --port COMx write-flash 0x0 FIBERPUNK_SENTRY_PRO.merged.bin
```

When it finishes, move the boot switch to the right and power-cycle.

To write only the application (settings stay as they are):

```bash
esptool --chip esp32 --port COMx write-flash 0x10000 FIBERPUNK_SENTRY_PRO.app.bin
```

---

## First setup

After a merged-image flash the camera starts its own Wi-Fi network.

1. On your phone or computer, join Wi-Fi **`ESP32_camera_<id>`**. The password is **`12345678`**. A “no internet” warning is normal.
2. Open [http://192.168.0.1](http://192.168.0.1). If the page asks for a login, try user `admin` and password `admin`.
3. Open the **Wi-Fi** tab. Enter your home Wi-Fi name and password, then **Save & Connect**.
4. In [Prusa Connect](https://connect.prusa3d.com): open the printer → **Camera** → **Add new other camera**. Copy the **token**.
5. Back on the camera page, open the **Camera** tab, paste the token, and click **Save**.
6. Set a useful photo resolution (the default is low) and a trigger interval, then **Save**.

The latest photo is at `http://<camera-ip>/saved-photo.jpg`.

The RGB LED shows the status. All three colors are active-low and are only switched on or off, or blinked.

The green LED is the Wi-Fi status light (the system status LED):

- blink every 400 ms — setup Wi-Fi is on
- blink every 800 ms — connecting to your Wi-Fi
- blink every 4 s — connected
- blink every 100 ms — a problem

The blue LED is the Prusa Connect status:

- on — the last photo upload or device info to Prusa Connect was OK
- off — no token yet, nothing sent yet, or the last upload failed

The red LED is the error light. It is on when at least one of these is true:

- your Wi-Fi is configured, but the camera has not been connected for 60 s
- the last photo capture failed (off again after the next good photo)
- the last photo upload or device info to Prusa Connect failed (for example a wrong token or no internet)

A missing token is not an error: the blue LED stays off and the red LED stays off. While the camera init fails and the camera restarts, the red LED is on for a moment.

| Green | Blue | Red | Meaning |
|-------|------|-----|---------|
| blink 400 ms | off | off | setup Wi-Fi (service AP), Wi-Fi not configured yet |
| blink 800 ms | off | off | connecting to your Wi-Fi |
| blink 4 s | off | off | Wi-Fi connected, no token or waiting for the first upload |
| blink 4 s | on | off | Wi-Fi connected, Prusa Connect OK |
| blink 4 s | off | on | Wi-Fi connected, last upload to Prusa Connect failed |
| blink 4 s | on or off | on | Wi-Fi connected, last photo capture failed |
| blink 100 ms | off | on after 60 s | Wi-Fi configured, but not connected |

The setup Wi-Fi turns off about 5 minutes after boot if nothing is connected to it. Power-cycle the camera to bring it back.

---

## Updating later

Do **not** use **Update from Cloud**.

Existing users of **v1.1.4-sentry.1** can update by uploading `FIBERPUNK_SENTRY_PRO.app.bin` via the web UI **Update from File**. Settings are kept.

The camera web page can install a file:

1. Download `FIBERPUNK_SENTRY_PRO.app.bin` from a Sentry release of this fork.
2. Open the camera page → **System**.
3. Choose that `.bin` file and click **Update from File**.
4. Reboot the camera when the page asks.

Settings stay in place when you update from the file. You can also flash `FIBERPUNK_SENTRY_PRO.app.bin` at `0x10000` with esptool, as shown above.

If an upload stops partway (for example because of flaky Wi-Fi), the camera keeps running the old firmware. Reboot it and upload again.

> **Warning:** **Update from Cloud** talks to official Prusa GitHub releases (`prusa3d/Prusa-Firmware-ESP32-Cam`). Those builds are for other boards (including AI-Thinker). Using cloud update can replace this Sentry port with firmware that does not match the Sentry hardware. Always update with `FIBERPUNK_SENTRY_PRO.app.bin` from this fork.

---

## Build from source

Use the `sentry-pro` branch. The tested tools are the same as in the repository README and `fw_build.sh`:

- [arduino-cli](https://arduino.github.io/arduino-cli/)
- ESP32 Arduino core **4.0.0**
- Board: `esp32:esp32:esp32cam`
- Partition scheme: **Minimal SPIFFS** (`min_spiffs`)
- CPU 240 MHz, flash 80 MHz, flash mode DIO

Libraries (installed by `fw_build.sh`):

- ArduinoJson 7.4.3
- ArduinoUniqueID 1.3.0
- AsyncTCP 3.6.1
- ESPAsyncWebServer 3.12.1
- DHTNEW 0.5.5
- WebSockets 2.7.2

On Linux or WSL, from the repository root:

```bash
# place the arduino-cli binary in this folder (see fw_build.sh header)
./fw_build.sh
```

The Sentry build is written to `build/output/FIBERPUNK_SENTRY_PRO.bin` (application image). That file is the same kind of image as `FIBERPUNK_SENTRY_PRO.app.bin` on the release: upload it with **Update from File**, or flash it at `0x10000`. For a first install, flash a merged image at `0x0`.

In `mcu_cfg.h`, only `FIBERPUNK_SENTRY_PRO` must be `true`. `fw_build.sh` sets that while it builds this board.

---

## Pin table

Hardware: ESP32-D0WD, 4 MB flash, 4 MB PSRAM, OV2640. Camera pins match AI-Thinker ESP32-CAM except power-down.

| Function | GPIO | Notes |
|----------|------|--------|
| Camera XCLK | 0 | |
| Camera SIOD / SIOC | 26 / 27 | |
| Camera Y2–Y9 | 5, 18, 19, 21, 36, 39, 34, 35 | |
| Camera VSYNC / HREF / PCLK | 25 / 23 / 22 | |
| Camera PWDN | — | Not connected (`-1`). GPIO 32 is the blue LED. |
| Camera RESET | — | Not connected (`-1`) |
| Status LED (green) | 33 | Active-low. Wi-Fi status, see the LED table above. |
| RGB red | 15 | Active-low. Shared with the SD card CMD line. |
| RGB green | 33 | Active-low |
| RGB blue | 32 | Active-low |
| Config reset | 12 | Hold to GND at boot to restore default settings |
| SD card CLK / CMD / DATA0 | 14 / 15 / 2 | SD card is **disabled** in this firmware |

---

## Known limitations

- **SD card is disabled.** GPIO 15 is the red LED, so this firmware does not use the card. Logs cannot be saved to SD.
- **RGB status LED.** Green shows the Wi-Fi state, blue shows Prusa Connect OK, red shows an error. See the LED table above.
- **No camera flash LED** on this board.
- **Cloud firmware update must not be used.** See the warning above.
- **A merged-image flash erases settings.** Back up first if you may want the factory firmware again.
- DHT temperature sensor support is compiled in (GPIO 13), but a stock Sentry Pro does not include that sensor.
- This port is unofficial and is not supported by Prusa or FiberPunk.
