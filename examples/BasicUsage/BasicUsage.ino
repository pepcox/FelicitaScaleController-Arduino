/**
 * FelicitaScale Basic Usage Example
 *
 * This example demonstrates how to:
 * - Connect to a Felicita coffee scale
 * - Read real-time weight measurements
 * - Monitor battery level
 * - Tare the scale
 * - Toggle between grams and ounces
 *
 * Hardware Required:
 * - ESP32 board (any variant with BLE)
 * - Felicita coffee scale (powered on and in range)
 *
 * How to use:
 * 1. Upload this sketch to your ESP32
 * 2. Open Serial Monitor at 115200 baud
 * 3. Turn on your Felicita scale
 * 4. The ESP32 will automatically scan and connect
 * 5. Use Serial commands to control the scale:
 *    - Send 't' to tare (reset to zero)
 *    - Send 'u' to toggle unit (grams/ounces)
 *    - Send 'd' to disconnect
 *    - Send 's' to scan and reconnect
 */

#include <FelicitaScale.h>

FelicitaScale scale;

void setup() {
    Serial.begin(115200);
    delay(1000);

    Serial.println("=================================");
    Serial.println("  Felicita Scale - ESP32 Demo");
    Serial.println("=================================");
    Serial.println();

    // Initialize the scale library
    if (!scale.begin()) {
        Serial.println("ERROR: Failed to initialize BLE!");
        while (1) delay(1000);
    }

    // Set up callback functions
    scale.onWeightChanged(onWeightChanged);
    scale.onConnectionChanged(onConnectionChanged);
    scale.onBatteryChanged(onBatteryChanged);

    // Start scanning for the scale
    Serial.println("Scanning for Felicita scale...");
    Serial.println("(Make sure your scale is powered on)");
    scale.startScanning(10);  // Scan for 10 seconds

    Serial.println();
    Serial.println("Commands:");
    Serial.println("  t - Tare (reset to zero)");
    Serial.println("  u - Toggle unit (g/oz)");
    Serial.println("  d - Disconnect");
    Serial.println("  s - Scan and connect");
    Serial.println("=================================");
}

void loop() {
    // Must call this in loop for tare command timing
    scale.loop();

    // Handle serial commands
    if (Serial.available()) {
        char cmd = Serial.read();

        switch (cmd) {
            case 't':
            case 'T':
                Serial.println("\n>>> Taring scale...");
                if (scale.tare()) {
                    Serial.println(">>> Tare command sent!");
                } else {
                    Serial.println(">>> ERROR: Not connected");
                }
                break;

            case 'u':
            case 'U':
                Serial.println("\n>>> Toggling unit...");
                if (scale.toggleUnit()) {
                    Serial.println(">>> Unit toggle command sent!");
                } else {
                    Serial.println(">>> ERROR: Not connected");
                }
                break;

            case 'd':
            case 'D':
                Serial.println("\n>>> Disconnecting...");
                scale.disconnect();
                break;

            case 's':
            case 'S':
                Serial.println("\n>>> Starting scan...");
                scale.startScanning(10);
                break;

            case '\n':
            case '\r':
                // Ignore newlines
                break;

            default:
                Serial.println("\n>>> Unknown command");
                break;
        }
    }

    delay(10);
}

// Callback: Called when weight changes (approximately 10 times per second)
void onWeightChanged(float weight, WeightUnit unit) {
    Serial.print("Weight: ");
    Serial.print(weight, 1);
    Serial.print(" ");
    Serial.println(unit == UNIT_GRAMS ? "g" : (unit == UNIT_OUNCES ? "oz" : "?"));
}

// Callback: Called when connection status changes
void onConnectionChanged(bool connected) {
    Serial.println();
    Serial.println("=================================");
    if (connected) {
        Serial.println("CONNECTED to Felicita scale!");
    } else {
        Serial.println("DISCONNECTED from scale");
    }
    Serial.println("=================================");
    Serial.println();
}

// Callback: Called when battery level is received
void onBatteryChanged(int batteryPercent) {
    Serial.print("Battery: ");
    Serial.print(batteryPercent);
    Serial.println("%");
}
