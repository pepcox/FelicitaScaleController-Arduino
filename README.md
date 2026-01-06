# FelicitaScale Arduino Library

<div align="center">

![License](https://img.shields.io/badge/license-MIT-blue.svg)
![Arduino](https://img.shields.io/badge/Arduino-Compatible-green.svg)
![ESP32](https://img.shields.io/badge/ESP32-Supported-orange.svg)
![Version](https://img.shields.io/badge/version-1.0.0-brightgreen.svg)

**Connect your Felicita coffee scale to ESP32 via Bluetooth Low Energy**

[Features](#features) • [Installation](#installation) • [Quick Start](#quick-start) • [Examples](#examples) • [API Reference](#api-reference) • [Hardware](#hardware-requirements)

</div>

---

## 📖 About

Arduino library for connecting to **Felicita Coffee Scale** via Bluetooth Low Energy (BLE). Read real-time weight measurements, monitor battery level, and control scale functions directly from your ESP32.

**Perfect for:**
- ☕ Coffee brewing automation
- 📊 Data logging and analytics
- 🏠 Home Assistant integration
- 🔬 Lab scale projects
- 📱 Custom scale interfaces

### Protocol

This library is based on reverse-engineered BLE protocol from the official Felicita Android app (v2.6). All functionality has been tested and verified to work reliably with Felicita coffee scales.

---

## ✨ Features

- 🔍 **Auto-discovery** - Automatically scans and connects to your scale
- ⚡ **Real-time data** - ~10 weight updates per second
- 🔋 **Battery monitoring** - Track scale battery level (0-100%)
- ⚖️ **Tare function** - Reset scale to zero via BLE
- 🔄 **Unit toggle** - Switch between grams and ounces
- 📞 **Event callbacks** - Reactive programming with weight/connection/battery callbacks
- 🎯 **Simple API** - Clean, intuitive interface
- 📝 **Well documented** - Extensive examples and API reference
- 🧪 **Production ready** - Tested and stable

---

## 🛠️ Hardware Requirements

### Recommended: ESP32 (⭐ Best Choice)

<table>
<tr>
<td width="50%">

**Why ESP32?**
- ✅ Built-in Bluetooth Low Energy
- ✅ Powerful (240 MHz, 520 KB RAM)
- ✅ WiFi included (IoT ready)
- ✅ Excellent Arduino support
- ✅ Low cost (~$6-10 USD)
- ✅ Large community

</td>
<td width="50%">

**Compatible Boards:**
- ESP32 DevKit V1 ⭐
- ESP32-WROOM-32
- ESP32-C3, ESP32-S3
- NodeMCU-32S
- TTGO T-Display
- Any ESP32 with BLE

</td>
</tr>
</table>

### Alternative Options

| Board | BLE | WiFi | Price | Support | Recommendation |
|-------|-----|------|-------|---------|----------------|
| **ESP32** | ✅ | ✅ | $6-10 | ⭐⭐⭐⭐⭐ | **Recommended** |
| Arduino Nano 33 BLE | ✅ | ❌ | ~$25 | ⭐⭐⭐⭐ | Good alternative |
| Arduino Nano 33 IoT | ❌ | ✅ | ~$25 | ❌ | Not compatible |
| ESP8266 | ❌ | ✅ | ~$4 | ❌ | Not compatible |
| HM-10/HM-11 | ⚠️ | ❌ | ~$5 | ❌ | Not recommended |

> ⚠️ **Note:** This library requires BLE Central mode. ESP8266, Arduino Uno, and basic HM-10 modules are **not supported**.

---

## 📦 Installation

### Method 1: Arduino Library Manager (Coming Soon)

```
Sketch → Include Library → Manage Libraries → Search "FelicitaScale" → Install
```

### Method 2: Manual Installation (Current)

1. **Download** this repository as ZIP or clone it:
   ```bash
   git clone https://github.com/yourusername/FelicitaScale-Arduino.git
   ```

2. **Copy** the folder to your Arduino libraries directory:
   - **Windows:** `Documents\Arduino\libraries\FelicitaScale\`
   - **Mac:** `~/Documents/Arduino/libraries/FelicitaScale/`
   - **Linux:** `~/Arduino/libraries/FelicitaScale/`

3. **Restart** Arduino IDE

### Method 3: ZIP Import

1. Download repository as ZIP
2. In Arduino IDE: `Sketch → Include Library → Add .ZIP Library`
3. Select the downloaded ZIP file

---

## 🚀 Quick Start

### 1. Setup ESP32 in Arduino IDE

If you haven't already, add ESP32 board support:

1. **File → Preferences**
2. Add to "Additional Board Manager URLs":
   ```
   https://raw.githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json
   ```
3. **Tools → Board → Boards Manager**
4. Search "esp32" and install **"esp32 by Espressif Systems"**

### 2. Basic Example

```cpp
#include <FelicitaScale.h>

FelicitaScale scale;

void setup() {
    Serial.begin(115200);

    // Initialize BLE
    scale.begin();

    // Set up callbacks
    scale.onWeightChanged([](float weight, WeightUnit unit) {
        Serial.print("Weight: ");
        Serial.print(weight, 1);
        Serial.println(unit == UNIT_GRAMS ? " g" : " oz");
    });

    scale.onConnectionChanged([](bool connected) {
        Serial.println(connected ? "Connected!" : "Disconnected");
    });

    scale.onBatteryChanged([](int percent) {
        Serial.print("Battery: ");
        Serial.print(percent);
        Serial.println("%");
    });

    // Start scanning for scale
    Serial.println("Scanning for Felicita scale...");
    scale.startScanning();
}

void loop() {
    scale.loop();  // ⚠️ Required! Handles tare timing
    delay(10);
}
```

### 3. Upload and Test

1. **Connect** your ESP32 via USB
2. **Select** board: `Tools → Board → ESP32 Dev Module`
3. **Select** port: `Tools → Port → (your ESP32 port)`
4. **Upload** the sketch
5. **Open** Serial Monitor (115200 baud)
6. **Turn on** your Felicita scale
7. **Watch** it connect automatically! ✨

---

## 📚 Examples

### Example 1: Basic Usage
Simple weight monitoring with serial output.
```
File → Examples → FelicitaScale → BasicUsage
```

### Example 2: With OLED Display
Display weight on 128x64 OLED screen with connection status and battery indicator.
```
File → Examples → FelicitaScale → WithOLED
```

**Requirements:**
- 0.96" OLED Display (SSD1306, I2C)
- Adafruit SSD1306 library
- Adafruit GFX library

**Wiring:**
```
OLED VCC → ESP32 3.3V
OLED GND → ESP32 GND
OLED SCL → ESP32 GPIO 22
OLED SDA → ESP32 GPIO 21
```

---

## 📘 API Reference

### Initialization

#### `bool begin()`
Initialize BLE hardware. Call once in `setup()`.

**Returns:** `true` if successful, `false` on error

```cpp
if (!scale.begin()) {
    Serial.println("BLE init failed!");
}
```

---

### Connection Management

#### `void startScanning(int duration = 5)`
Start scanning for Felicita scale. Auto-connects when found.

**Parameters:**
- `duration` - Scan duration in seconds (default: 5)

```cpp
scale.startScanning(10);  // Scan for 10 seconds
```

#### `void stopScanning()`
Stop BLE scanning.

#### `bool connect(String address)`
Connect to specific device by MAC address.

**Parameters:**
- `address` - MAC address (e.g., "AA:BB:CC:DD:EE:FF")

**Returns:** `true` if connection successful

```cpp
scale.connect("AA:BB:CC:DD:EE:FF");
```

#### `void disconnect()`
Disconnect from scale.

#### `bool isConnected()`
Check if currently connected.

**Returns:** `true` if connected

```cpp
if (scale.isConnected()) {
    scale.tare();
}
```

#### `ConnectionStatus getStatus()`
Get current connection status.

**Returns:** One of:
- `STATUS_DISCONNECTED`
- `STATUS_SCANNING`
- `STATUS_CONNECTING`
- `STATUS_CONNECTED`

```cpp
if (scale.getStatus() == STATUS_CONNECTED) {
    Serial.println("Ready!");
}
```

---

### Scale Commands

#### `bool tare()`
Reset scale to zero (tare function).

**Returns:** `true` if command sent successfully

```cpp
scale.tare();  // Reset scale to 0.0
```

> ⚠️ **Important:** You must call `scale.loop()` in your main loop for tare to work correctly. The tare command requires a 200ms delay between prepare and execute commands.

#### `bool toggleUnit()`
Toggle between grams and ounces.

**Returns:** `true` if command sent successfully

```cpp
scale.toggleUnit();  // Switch g ↔ oz
```

#### `bool sendCommand(uint8_t command)`
Send custom command to scale.

**Parameters:**
- `command` - Command byte

**Available commands:**
- `CMD_TARE_PREPARE` (0x43) - Prepare for tare
- `CMD_TARE` (0x54) - Tare command
- `CMD_UNIT_TOGGLE` (0x55) - Toggle unit

```cpp
scale.sendCommand(CMD_UNIT_TOGGLE);
```

---

### Callbacks

#### `void onWeightChanged(WeightCallback callback)`
Register callback for weight updates (~10 times/second).

**Callback signature:** `void(float weight, WeightUnit unit)`

```cpp
scale.onWeightChanged([](float weight, WeightUnit unit) {
    Serial.println(weight);
});
```

#### `void onConnectionChanged(ConnectionCallback callback)`
Register callback for connection status changes.

**Callback signature:** `void(bool connected)`

```cpp
scale.onConnectionChanged([](bool connected) {
    digitalWrite(LED_PIN, connected ? HIGH : LOW);
});
```

#### `void onBatteryChanged(BatteryCallback callback)`
Register callback for battery level updates.

**Callback signature:** `void(int batteryPercent)`

```cpp
scale.onBatteryChanged([](int percent) {
    Serial.print("Battery: ");
    Serial.print(percent);
    Serial.println("%");
});
```

---

### Data Access

#### `WeightData getCurrentData()`
Get current weight, unit, and battery level.

**Returns:** `WeightData` struct with:
- `float weight` - Current weight
- `WeightUnit unit` - `UNIT_GRAMS`, `UNIT_OUNCES`, or `UNIT_UNKNOWN`
- `int batteryPercent` - Battery level (0-100, or -1 if unknown)

```cpp
WeightData data = scale.getCurrentData();
Serial.print("Weight: ");
Serial.print(data.weight);
Serial.print(" Battery: ");
Serial.print(data.batteryPercent);
Serial.println("%");
```

---

### Main Loop

#### `void loop()`
**⚠️ MUST** be called in your main `loop()` function!

This handles the 200ms delay required between tare prepare and tare commands.

```cpp
void loop() {
    scale.loop();  // Required!

    // Your other code here
    delay(10);
}
```

---

## 🔌 BLE Protocol Details

### Service & Characteristics

- **Service UUID:** `0000FFE0-0000-1000-8000-00805F9B34FB`
- **Characteristic UUID:** `0000FFE1-0000-1000-8000-00805F9B34FB`
- **Device Name:** `FELICITA`

### Data Format (16-18 bytes)

| Byte | Description |
|------|-------------|
| 0-1  | Header (0x01, 0x02) |
| 2    | Sign ('+' = 0x2B, '-' = 0x2D) |
| 3-6  | Weight digits (grams) |
| 7    | Decimal digit (grams) |
| 3-4  | Weight digits (ounces) |
| 5-8  | Decimal digits (ounces) |
| 9-10 | Unit (" g" = 0x20,0x67 OR "oz" = 0x6F,0x7A) |
| 15   | Battery (137-152 → 0-100%) |

### Commands

| Command | Byte | Description |
|---------|------|-------------|
| **Prepare** | 0x43 ('C') | Prepare for tare (sent first) |
| **Tare** | 0x54 ('T') | Reset to zero (sent 200ms after prepare) |
| **Toggle Unit** | 0x55 ('U') | Switch between grams and ounces |

> **Note:** Mode toggling (weight-only, timer, auto-timer modes) requires long-press on the scale's physical power button and is **not controllable via BLE**.

---

## 🛒 Shopping List

### Minimal Setup (~$10 USD)
- **ESP32 DevKit V1** - $6-8 ([AliExpress](https://www.aliexpress.com/w/wholesale-esp32-devkit.html) | [Amazon](https://www.amazon.com/s?k=esp32+devkit))
- **USB Cable (Micro-USB)** - $2-3

### With Display (~$15 USD)
- **ESP32 DevKit V1** - $6-8
- **0.96" OLED Display** (SSD1306, I2C) - $3-5
- **Jumper wires** - $2-3

### Premium Setup (~$20 USD)
- **TTGO T-Display ESP32** - $15-18
  - Built-in 1.14" color LCD
  - No wiring needed
  - Perfect for displaying weight!

### Portable Setup (~$30 USD)
- **ESP32 DevKit** - $6-8
- **0.96" OLED Display** - $3-5
- **3.7V LiPo Battery** (1000mAh+) - $5-8
- **TP4056 Charging Module** - $2-3
- **On/off switch** - $1-2
- **Enclosure** - DIY or $5-10

---

## 🧩 Project Ideas

### ☕ Coffee Brewing Automation
```cpp
// Auto-stop brewing at target weight
void onWeightChanged(float weight, WeightUnit unit) {
    if (weight >= TARGET_WEIGHT) {
        stopPump();
        playBeep();
    }
}
```

### 📊 Data Logging with WiFi
```cpp
#include <WiFi.h>
#include <HTTPClient.h>

void onWeightChanged(float weight, WeightUnit unit) {
    HTTPClient http;
    http.begin("http://yourserver.com/log");
    String json = "{\"weight\":" + String(weight) + "}";
    http.POST(json);
    http.end();
}
```

### 🏠 Home Assistant Integration
```cpp
#include <PubSubClient.h>  // MQTT

void onWeightChanged(float weight, WeightUnit unit) {
    String topic = "homeassistant/sensor/scale/weight";
    String payload = String(weight);
    mqtt.publish(topic.c_str(), payload.c_str());
}
```

### 🎮 Physical Tare Button
```cpp
#define BUTTON_PIN 4

void setup() {
    pinMode(BUTTON_PIN, INPUT_PULLUP);
}

void loop() {
    scale.loop();

    if (digitalRead(BUTTON_PIN) == LOW) {
        scale.tare();
        delay(500);  // Debounce
    }
}
```

---

## ❓ Troubleshooting

### Scale not found during scan

**Solutions:**
1. Ensure scale is powered on
2. Scale must be within 10 meters (30 feet)
3. Disconnect scale from phone/tablet (can only connect to one device)
4. Restart the scale
5. Increase scan duration: `scale.startScanning(15)`

### BLE initialization failed

**Solutions:**
1. Verify you have ESP32 (not ESP8266 - check markings on chip)
2. Some cheap clones don't have BLE - try different board
3. Update ESP32 board package: Tools → Board → Boards Manager → Update
4. Try different USB cable/port

### Connection drops frequently

**Solutions:**
1. Reduce distance between ESP32 and scale
2. Remove obstacles (metal objects, other BLE devices)
3. Add auto-reconnect logic:
   ```cpp
   void onConnectionChanged(bool connected) {
       if (!connected) {
           delay(2000);
           scale.startScanning();
       }
   }
   ```

### Weight readings seem incorrect

**Solutions:**
1. Ensure scale is on stable surface
2. Restart scale to reset BLE stack
3. Check that you're not connected to multiple devices
4. Verify scale firmware is up-to-date (via official app)

### Tare command doesn't work

**Solutions:**
1. **Most common:** Ensure `scale.loop()` is called in main loop
2. Check connection: `scale.isConnected()`
3. Wait 1 second between tare commands
4. Try sending manual tare:
   ```cpp
   scale.sendCommand(CMD_TARE_PREPARE);
   delay(200);
   scale.sendCommand(CMD_TARE);
   ```

### Port not detected (Windows)

**Solution:** Install CH340 or CP2102 USB driver
- [CH340 Driver Download](http://www.wch.cn/downloads/CH341SER_ZIP.html)
- [CP2102 Driver Download](https://www.silabs.com/developers/usb-to-uart-bridge-vcp-drivers)

---

## 🤝 Contributing

Contributions are welcome! Please feel free to submit a Pull Request.

### Development Setup

1. Fork this repository
2. Create your feature branch: `git checkout -b feature/amazing-feature`
3. Commit your changes: `git commit -m 'Add amazing feature'`
4. Push to the branch: `git push origin feature/amazing-feature`
5. Open a Pull Request

### Code Style

- Follow Arduino library style guide
- Use 4 spaces for indentation
- Comment public methods
- Add examples for new features

---

## 📄 License

This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.

```
MIT License

Copyright (c) 2026 Pepcox

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
```

---

## 🙏 Acknowledgments

- Protocol reverse-engineered from official Felicita Android app (v2.6)
- Inspired by the coffee community's need for open integration
- Built with ❤️ for the maker community

---

## 📞 Support

- **Issues:** [GitHub Issues](https://github.com/yourusername/FelicitaScale-Arduino/issues)
- **Discussions:** [GitHub Discussions](https://github.com/yourusername/FelicitaScale-Arduino/discussions)
- **Documentation:** See [QUICK_START.md](QUICK_START.md) for detailed setup guide

---

## ⭐ Star History

If this library helped you, please consider giving it a star! ⭐

---

<div align="center">

**Made with ☕ by coffee enthusiasts, for coffee enthusiasts**

[⬆ Back to Top](#felicitascale-arduino-library)

</div>
