# Quick Start Guide - FelicitaScale Arduino Library

## What You Need

### Hardware
- **ESP32 board** (any variant with BLE) - **~$6-8 USD**
- USB cable (Micro-USB or USB-C depending on board)
- Felicita coffee scale

### Where to Buy ESP32
- **AliExpress**: Search "ESP32 DevKit V1" (~$6, 2-4 week shipping)
- **Amazon**: Search "ESP32 development board" (~$8-12, 2-day shipping)
- **Local electronics store**: Adafruit, SparkFun, etc.

**Recommended Board**: ESP32 DevKit V1 (most common, best support)

## Installation (5 minutes)

### Step 1: Install ESP32 Support in Arduino IDE

1. Open Arduino IDE
2. Go to **File → Preferences**
3. Add this URL to "Additional Board Manager URLs":
   ```
   https://raw.githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json
   ```
4. Click **OK**
5. Go to **Tools → Board → Boards Manager**
6. Search for "esp32"
7. Install **"esp32 by Espressif Systems"**
8. Wait for installation to complete

### Step 2: Install FelicitaScale Library

**Method A: Manual (Recommended for now)**
1. Download the library folder: `/Users/pepcox/Projects/FelicitaScale-Arduino/`
2. Copy to: `~/Documents/Arduino/libraries/FelicitaScale/`
3. Restart Arduino IDE

**Method B: ZIP Install**
1. Compress the library folder to ZIP
2. In Arduino IDE: **Sketch → Include Library → Add .ZIP Library**
3. Select the ZIP file

### Step 3: Configure Arduino IDE

1. Go to **Tools → Board → ESP32 Arduino → ESP32 Dev Module**
2. Go to **Tools → Port** and select your ESP32's port
   - Mac/Linux: `/dev/cu.usbserial-XXXX` or `/dev/ttyUSB0`
   - Windows: `COM3`, `COM4`, etc.

### Step 4: Upload Example

1. Go to **File → Examples → FelicitaScale → BasicUsage**
2. Click **Upload** button (→)
3. Wait for "Done uploading"

### Step 5: Test It!

1. Open **Tools → Serial Monitor**
2. Set baud rate to **115200**
3. Turn on your Felicita scale
4. Watch the ESP32 connect automatically!
5. See weight updates in real-time

## Troubleshooting

### "Port not found" Error

**Solution**: Install CH340/CP2102 USB driver
- **Windows**: [CH340 Driver](http://www.wch.cn/downloads/CH341SER_ZIP.html)
- **Mac**: Usually works without driver on macOS 10.13+
- **Linux**: Usually works without driver

### "Board not detected" Error

**Solution**:
1. Try a different USB cable (data cable, not charge-only)
2. Hold BOOT button while uploading
3. Press RESET button after upload starts

### "BLE init failed" Error

**Solution**:
- Make sure you have a real ESP32 (not ESP8266)
- Some cheap clones don't have BLE - try different board
- Check that ESP32 board package is installed correctly

### Scale Not Found

**Solution**:
1. Make sure scale is ON
2. Keep scale within 10 meters
3. Scale not connected to phone/other device
4. Increase scan time: `scale.startScanning(15);`

## Next Steps

### Display Weight on OLED Screen

See: `examples/WithOLED/WithOLED.ino`

You'll need:
- 0.96" OLED display (SSD1306, I2C) - ~$3-5 USD
- 4 jumper wires
- Adafruit SSD1306 library (install via Library Manager)

### Make It Wireless

The ESP32 has WiFi! You can:
- Send weight data to your phone via WiFi
- Log data to cloud (MQTT, HTTP)
- Create web dashboard
- Integrate with Home Assistant

**Example**: Send weight via HTTP POST
```cpp
#include <WiFi.h>
#include <HTTPClient.h>

void onWeightChanged(float weight, WeightUnit unit) {
    HTTPClient http;
    http.begin("http://your-server.com/weight");
    http.addHeader("Content-Type", "application/json");
    String json = "{\"weight\":" + String(weight) + "}";
    http.POST(json);
    http.end();
}
```

### Add Buttons for Control

Add physical buttons to:
- Tare the scale (GPIO pin with pull-up resistor)
- Toggle units
- Disconnect/reconnect

**Example**:
```cpp
#define TARE_BUTTON_PIN 4

void setup() {
    pinMode(TARE_BUTTON_PIN, INPUT_PULLUP);
}

void loop() {
    scale.loop();

    if (digitalRead(TARE_BUTTON_PIN) == LOW) {
        scale.tare();
        delay(500);  // Debounce
    }
}
```

## Support

- **Examples**: See `examples/` folder
- **Full API**: See `README.md`
- **Issues**: Open GitHub issue (if published)

## Hardware Recommendations

### Budget Setup (~$10)
- ESP32 DevKit V1: $6-8
- USB cable: $2-3

### Display Setup (~$15)
- ESP32 DevKit V1: $6-8
- 0.96" OLED Display: $3-5
- Jumper wires: $2-3

### Premium Setup (~$20)
- TTGO T-Display ESP32: $15-18
  - Built-in 1.14" color LCD!
  - No wiring needed
  - Perfect for displaying weight

### Portable Setup (~$30)
- ESP32 DevKit: $6-8
- 0.96" OLED: $3-5
- 3.7V LiPo Battery: $5-8
- TP4056 Charging Module: $2-3
- 3D printed case: DIY

## Pin Reference (ESP32)

### Default I2C Pins (for OLED)
- **SDA**: GPIO 21
- **SCL**: GPIO 22
- **VCC**: 3.3V
- **GND**: GND

### Available GPIO Pins for Buttons/LEDs
Safe to use: 2, 4, 5, 12, 13, 14, 15, 16, 17, 18, 19, 23, 25, 26, 27, 32, 33

**Avoid**: 0, 1, 6-11 (used by flash), 34-39 (input only)

## Code Examples

### Simple Weight Logger
```cpp
#include <FelicitaScale.h>

FelicitaScale scale;

void setup() {
    Serial.begin(115200);
    scale.begin();
    scale.onWeightChanged([](float w, WeightUnit u) {
        Serial.printf("%.1f %s\n", w, u == UNIT_GRAMS ? "g" : "oz");
    });
    scale.startScanning();
}

void loop() {
    scale.loop();
}
```

### LED Status Indicator
```cpp
#define LED_PIN 2

void onConnectionChanged(bool connected) {
    digitalWrite(LED_PIN, connected ? HIGH : LOW);
}

void setup() {
    pinMode(LED_PIN, OUTPUT);
    scale.begin();
    scale.onConnectionChanged(onConnectionChanged);
    scale.startScanning();
}
```

### Auto-Tare When Object Removed
```cpp
float lastWeight = 0;

void onWeightChanged(float weight, WeightUnit unit) {
    if (lastWeight > 10 && weight < 1) {
        // Object removed, auto-tare
        delay(1000);
        scale.tare();
    }
    lastWeight = weight;
}
```

Enjoy your Felicita scale integration!
