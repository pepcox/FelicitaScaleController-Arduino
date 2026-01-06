/**
 * FelicitaScale with OLED Display Example
 *
 * Displays weight, unit, battery, and connection status on a 128x64 OLED screen.
 *
 * Hardware Required:
 * - ESP32 board
 * - 0.96" OLED Display (SSD1306, 128x64, I2C)
 * - Felicita coffee scale
 *
 * Wiring (OLED to ESP32):
 * - VCC → 3.3V
 * - GND → GND
 * - SCL → GPIO 22
 * - SDA → GPIO 21
 *
 * Required Libraries:
 * - FelicitaScale (this library)
 * - Adafruit SSD1306
 * - Adafruit GFX Library
 *
 * Install via Library Manager:
 * - Search "Adafruit SSD1306"
 * - Search "Adafruit GFX"
 */

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <FelicitaScale.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define SCREEN_ADDRESS 0x3C

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);
FelicitaScale scale;

// State variables
float currentWeight = 0.0;
WeightUnit currentUnit = UNIT_GRAMS;
int currentBattery = -1;
bool isConnected = false;

void setup() {
    Serial.begin(115200);
    delay(1000);

    Serial.println("Felicita Scale with OLED Display");

    // Initialize OLED display
    if (!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
        Serial.println("ERROR: OLED display not found!");
        while (1) delay(1000);
    }

    // Show splash screen
    showSplash();
    delay(2000);

    // Initialize BLE
    if (!scale.begin()) {
        Serial.println("ERROR: Failed to initialize BLE!");
        displayError("BLE Init Failed");
        while (1) delay(1000);
    }

    // Set up callbacks
    scale.onWeightChanged(onWeightChanged);
    scale.onConnectionChanged(onConnectionChanged);
    scale.onBatteryChanged(onBatteryChanged);

    // Start scanning
    displayScanning();
    scale.startScanning(10);
}

void loop() {
    scale.loop();

    // Update display periodically
    static unsigned long lastUpdate = 0;
    if (millis() - lastUpdate > 100) {  // Update every 100ms
        updateDisplay();
        lastUpdate = millis();
    }

    delay(10);
}

void showSplash() {
    display.clearDisplay();
    display.setTextSize(2);
    display.setTextColor(SSD1306_WHITE);
    display.setCursor(10, 15);
    display.println("FELICITA");
    display.setTextSize(1);
    display.setCursor(25, 40);
    display.println("Coffee Scale");
    display.display();
}

void displayScanning() {
    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);
    display.setCursor(0, 0);
    display.println("Scanning...");
    display.println();
    display.println("Turn on your");
    display.println("Felicita scale");
    display.display();
}

void displayError(const char* message) {
    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);
    display.setCursor(0, 0);
    display.println("ERROR:");
    display.println();
    display.println(message);
    display.display();
}

void updateDisplay() {
    display.clearDisplay();

    // Connection status bar
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);
    if (isConnected) {
        display.setCursor(0, 0);
        display.print("CONNECTED");

        // Battery indicator
        if (currentBattery >= 0) {
            display.setCursor(90, 0);
            display.print(currentBattery);
            display.print("%");

            // Draw battery icon
            drawBatteryIcon(currentBattery);
        }
    } else {
        display.setCursor(0, 0);
        display.print("DISCONNECTED");
    }

    // Divider line
    display.drawLine(0, 10, 128, 10, SSD1306_WHITE);

    if (isConnected) {
        // Weight display (large)
        display.setTextSize(3);
        display.setCursor(5, 25);

        char weightStr[10];
        dtostrf(currentWeight, 5, 1, weightStr);
        display.print(weightStr);

        // Unit display
        display.setTextSize(2);
        display.setCursor(5, 52);
        if (currentUnit == UNIT_GRAMS) {
            display.print("grams");
        } else if (currentUnit == UNIT_OUNCES) {
            display.print("ounces");
        } else {
            display.print("?");
        }
    } else {
        // Show waiting message
        display.setTextSize(1);
        display.setCursor(20, 30);
        display.println("Waiting for");
        display.setCursor(35, 42);
        display.println("scale...");
    }

    display.display();
}

void drawBatteryIcon(int percent) {
    int x = 110;
    int y = 1;
    int width = 15;
    int height = 7;

    // Battery outline
    display.drawRect(x, y, width, height, SSD1306_WHITE);
    // Battery tip
    display.drawLine(x + width, y + 2, x + width, y + height - 3, SSD1306_WHITE);

    // Fill based on percentage
    int fillWidth = (width - 2) * percent / 100;
    if (fillWidth > 0) {
        display.fillRect(x + 1, y + 1, fillWidth, height - 2, SSD1306_WHITE);
    }
}

void onWeightChanged(float weight, WeightUnit unit) {
    currentWeight = weight;
    currentUnit = unit;
}

void onConnectionChanged(bool connected) {
    isConnected = connected;
    Serial.println(connected ? "Connected!" : "Disconnected");

    if (!connected) {
        // Automatically try to reconnect after 5 seconds
        delay(5000);
        if (!scale.isConnected()) {
            Serial.println("Attempting reconnect...");
            displayScanning();
            scale.startScanning(10);
        }
    }
}

void onBatteryChanged(int percent) {
    currentBattery = percent;
    Serial.print("Battery: ");
    Serial.print(percent);
    Serial.println("%");
}
