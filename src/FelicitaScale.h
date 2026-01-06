/**
 * FelicitaScale Arduino Library
 *
 * A library for connecting to Felicita coffee scale via BLE
 * Compatible with ESP32 boards
 *
 * Based on reverse-engineered protocol from Felicita Android app
 */

#ifndef FELICITA_SCALE_H
#define FELICITA_SCALE_H

#include <Arduino.h>
#include <BLEDevice.h>
#include <BLEUtils.h>
#include <BLEScan.h>
#include <BLEAdvertisedDevice.h>

// BLE Service and Characteristic UUIDs
#define FELICITA_SERVICE_UUID        "0000FFE0-0000-1000-8000-00805F9B34FB"
#define FELICITA_CHARACTERISTIC_UUID "0000FFE1-0000-1000-8000-00805F9B34FB"
#define FELICITA_DEVICE_NAME         "FELICITA"

// Scale commands
#define CMD_TARE_PREPARE  0x43  // 'C' - Prepare for tare (sent before tare)
#define CMD_TARE          0x54  // 'T' - Tare/Reset to zero
#define CMD_UNIT_TOGGLE   0x55  // 'U' - Toggle unit (grams/ounces)

enum WeightUnit {
    UNIT_GRAMS,
    UNIT_OUNCES,
    UNIT_UNKNOWN
};

enum ConnectionStatus {
    STATUS_DISCONNECTED,
    STATUS_SCANNING,
    STATUS_CONNECTING,
    STATUS_CONNECTED
};

struct WeightData {
    float weight;
    WeightUnit unit;
    int batteryPercent;
};

// Callback function types
typedef void (*WeightCallback)(float weight, WeightUnit unit);
typedef void (*ConnectionCallback)(bool connected);
typedef void (*BatteryCallback)(int batteryPercent);

class FelicitaScale {
public:
    FelicitaScale();

    // Connection management
    bool begin();                           // Initialize BLE
    void startScanning(int duration = 5);   // Start scanning for scale (duration in seconds)
    void stopScanning();                    // Stop scanning
    bool connect(String address);           // Connect to specific device by MAC address
    void disconnect();                      // Disconnect from scale
    bool isConnected();                     // Check connection status
    ConnectionStatus getStatus();           // Get current connection status

    // Scale commands
    bool tare();                           // Reset scale to zero
    bool toggleUnit();                     // Switch between grams and ounces
    bool sendCommand(uint8_t command);     // Send custom command

    // Callbacks
    void onWeightChanged(WeightCallback callback);
    void onConnectionChanged(ConnectionCallback callback);
    void onBatteryChanged(BatteryCallback callback);

    // Get current data
    WeightData getCurrentData();

    // Must be called in loop()
    void loop();

    // For internal use by BLE callbacks
    void _onNotify(uint8_t* data, size_t length);
    void _onConnect();
    void _onDisconnect();
    void _onDeviceFound(BLEAdvertisedDevice* device);

private:
    BLEClient* bleClient;
    BLERemoteCharacteristic* characteristic;
    BLEScan* bleScan;

    ConnectionStatus status;
    bool autoConnect;
    String targetAddress;

    WeightData currentData;

    WeightCallback weightCallback;
    ConnectionCallback connectionCallback;
    BatteryCallback batteryCallback;

    unsigned long tareCommandTime;
    bool tarePreparesent;

    void parseScaleData(uint8_t* data, size_t length);
    float parseWeightGrams(uint8_t* data);
    float parseWeightOunces(uint8_t* data);
    bool writeCommand(uint8_t command);
};

// Global instance for callbacks
extern FelicitaScale* _felicitaScaleInstance;

#endif
