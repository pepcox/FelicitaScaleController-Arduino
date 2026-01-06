/**
 * FelicitaScale Arduino Library - Implementation
 */

#include "FelicitaScale.h"

// Global instance pointer for callbacks
FelicitaScale* _felicitaScaleInstance = nullptr;

// BLE Callback Classes
class MyClientCallback : public BLEClientCallbacks {
    void onConnect(BLEClient* client) {
        if (_felicitaScaleInstance) {
            _felicitaScaleInstance->_onConnect();
        }
    }

    void onDisconnect(BLEClient* client) {
        if (_felicitaScaleInstance) {
            _felicitaScaleInstance->_onDisconnect();
        }
    }
};

class MyAdvertisedDeviceCallbacks : public BLEAdvertisedDeviceCallbacks {
    void onResult(BLEAdvertisedDevice advertisedDevice) {
        if (_felicitaScaleInstance) {
            _felicitaScaleInstance->_onDeviceFound(&advertisedDevice);
        }
    }
};

static void notifyCallback(BLERemoteCharacteristic* characteristic, uint8_t* data, size_t length, bool isNotify) {
    if (_felicitaScaleInstance) {
        _felicitaScaleInstance->_onNotify(data, length);
    }
}

// Constructor
FelicitaScale::FelicitaScale() {
    bleClient = nullptr;
    characteristic = nullptr;
    bleScan = nullptr;
    status = STATUS_DISCONNECTED;
    autoConnect = true;
    weightCallback = nullptr;
    connectionCallback = nullptr;
    batteryCallback = nullptr;
    tareCommandTime = 0;
    tarePreparesent = false;

    currentData.weight = 0.0;
    currentData.unit = UNIT_UNKNOWN;
    currentData.batteryPercent = -1;

    _felicitaScaleInstance = this;
}

bool FelicitaScale::begin() {
    Serial.println("[FelicitaScale] Initializing BLE...");
    BLEDevice::init("ESP32");

    bleScan = BLEDevice::getScan();
    bleScan->setAdvertisedDeviceCallbacks(new MyAdvertisedDeviceCallbacks());
    bleScan->setActiveScan(true);
    bleScan->setInterval(100);
    bleScan->setWindow(99);

    bleClient = BLEDevice::createClient();
    bleClient->setClientCallbacks(new MyClientCallback());

    Serial.println("[FelicitaScale] BLE initialized");
    return true;
}

void FelicitaScale::startScanning(int duration) {
    if (status == STATUS_SCANNING) {
        Serial.println("[FelicitaScale] Already scanning");
        return;
    }

    status = STATUS_SCANNING;
    autoConnect = true;
    Serial.println("[FelicitaScale] Starting BLE scan...");
    bleScan->start(duration, false);
}

void FelicitaScale::stopScanning() {
    if (status == STATUS_SCANNING) {
        bleScan->stop();
        status = STATUS_DISCONNECTED;
        Serial.println("[FelicitaScale] Scan stopped");
    }
}

bool FelicitaScale::connect(String address) {
    if (status == STATUS_CONNECTED || status == STATUS_CONNECTING) {
        Serial.println("[FelicitaScale] Already connected or connecting");
        return false;
    }

    status = STATUS_CONNECTING;
    Serial.print("[FelicitaScale] Connecting to: ");
    Serial.println(address);

    BLEAddress bleAddress(address.c_str());
    if (!bleClient->connect(bleAddress)) {
        Serial.println("[FelicitaScale] Failed to connect");
        status = STATUS_DISCONNECTED;
        return false;
    }

    // Get service
    BLERemoteService* service = bleClient->getService(FELICITA_SERVICE_UUID);
    if (service == nullptr) {
        Serial.println("[FelicitaScale] Failed to find service");
        bleClient->disconnect();
        status = STATUS_DISCONNECTED;
        return false;
    }

    // Get characteristic
    characteristic = service->getCharacteristic(FELICITA_CHARACTERISTIC_UUID);
    if (characteristic == nullptr) {
        Serial.println("[FelicitaScale] Failed to find characteristic");
        bleClient->disconnect();
        status = STATUS_DISCONNECTED;
        return false;
    }

    // Register for notifications
    if (characteristic->canNotify()) {
        characteristic->registerForNotify(notifyCallback);
    }

    status = STATUS_CONNECTED;
    Serial.println("[FelicitaScale] Connected successfully!");

    if (connectionCallback) {
        connectionCallback(true);
    }

    return true;
}

void FelicitaScale::disconnect() {
    if (bleClient && bleClient->isConnected()) {
        bleClient->disconnect();
    }
    status = STATUS_DISCONNECTED;
}

bool FelicitaScale::isConnected() {
    return status == STATUS_CONNECTED && bleClient && bleClient->isConnected();
}

ConnectionStatus FelicitaScale::getStatus() {
    return status;
}

bool FelicitaScale::tare() {
    if (!isConnected()) {
        Serial.println("[FelicitaScale] Not connected - cannot tare");
        return false;
    }

    // Send prepare command
    Serial.println("[FelicitaScale] Sending tare sequence...");
    if (!writeCommand(CMD_TARE_PREPARE)) {
        return false;
    }

    // Mark that we need to send tare command after 200ms
    tarePreparesent = true;
    tareCommandTime = millis();

    return true;
}

bool FelicitaScale::toggleUnit() {
    if (!isConnected()) {
        Serial.println("[FelicitaScale] Not connected - cannot toggle unit");
        return false;
    }

    Serial.println("[FelicitaScale] Toggling unit...");
    return writeCommand(CMD_UNIT_TOGGLE);
}

bool FelicitaScale::sendCommand(uint8_t command) {
    return writeCommand(command);
}

bool FelicitaScale::writeCommand(uint8_t command) {
    if (!isConnected() || !characteristic) {
        return false;
    }

    uint8_t data[1] = { command };
    characteristic->writeValue(data, 1);
    return true;
}

void FelicitaScale::onWeightChanged(WeightCallback callback) {
    weightCallback = callback;
}

void FelicitaScale::onConnectionChanged(ConnectionCallback callback) {
    connectionCallback = callback;
}

void FelicitaScale::onBatteryChanged(BatteryCallback callback) {
    batteryCallback = callback;
}

WeightData FelicitaScale::getCurrentData() {
    return currentData;
}

void FelicitaScale::loop() {
    // Handle tare command sequence (200ms delay between prepare and tare)
    if (tarePreparesent && (millis() - tareCommandTime >= 200)) {
        writeCommand(CMD_TARE);
        tarePreparesent = false;
        Serial.println("[FelicitaScale] Tare command sent");
    }
}

void FelicitaScale::_onNotify(uint8_t* data, size_t length) {
    parseScaleData(data, length);
}

void FelicitaScale::_onConnect() {
    Serial.println("[FelicitaScale] BLE connected event");
}

void FelicitaScale::_onDisconnect() {
    Serial.println("[FelicitaScale] BLE disconnected event");
    status = STATUS_DISCONNECTED;
    if (connectionCallback) {
        connectionCallback(false);
    }
}

void FelicitaScale::_onDeviceFound(BLEAdvertisedDevice* device) {
    String deviceName = device->getName().c_str();

    if (deviceName == FELICITA_DEVICE_NAME && autoConnect) {
        Serial.print("[FelicitaScale] Found Felicita scale: ");
        Serial.println(device->getAddress().toString().c_str());

        stopScanning();
        connect(device->getAddress().toString().c_str());
    }
}

void FelicitaScale::parseScaleData(uint8_t* data, size_t length) {
    if (length < 16) {
        Serial.printf("[FelicitaScale] Data too short: %d bytes\n", length);
        return;
    }

    // Parse unit (bytes 9-10)
    uint8_t unitByte1 = data[9];
    uint8_t unitByte2 = data[10];

    WeightUnit unit;
    if (unitByte1 == 0x20 && unitByte2 == 0x67) {
        unit = UNIT_GRAMS;  // " g"
    } else if (unitByte1 == 0x6F && unitByte2 == 0x7A) {
        unit = UNIT_OUNCES;  // "oz"
    } else {
        unit = UNIT_UNKNOWN;
        Serial.printf("[FelicitaScale] Unknown unit: 0x%02X 0x%02X\n", unitByte1, unitByte2);
    }

    // Parse weight
    float weight = (unit == UNIT_GRAMS) ? parseWeightGrams(data) : parseWeightOunces(data);

    // Parse battery level (byte 15: 137-152 maps to 0-100%)
    int batteryRaw = data[15];
    int batteryPercent = -1;
    if (batteryRaw >= 137 && batteryRaw <= 152) {
        batteryPercent = ((batteryRaw - 137) * 100) / 15;
    }

    // Update current data
    currentData.weight = weight;
    currentData.unit = unit;
    currentData.batteryPercent = batteryPercent;

    // Trigger callbacks
    if (weightCallback) {
        weightCallback(weight, unit);
    }

    if (batteryPercent >= 0 && batteryCallback) {
        batteryCallback(batteryPercent);
    }
}

float FelicitaScale::parseWeightGrams(uint8_t* data) {
    // Grams format: byte[2]=sign, byte[3-6]=digits before decimal, byte[7]=digit after decimal
    bool negative = (data[2] != 43 && data[2] == 45);  // 43='+', 45='-'

    int digit1 = data[3] - 48;
    int digit2 = data[4] - 48;
    int digit3 = data[5] - 48;
    int digit4 = data[6] - 48;
    int decimal = data[7] - 48;

    float weight = digit1 * 1000.0 + digit2 * 100.0 + digit3 * 10.0 + digit4 + decimal * 0.1;

    return negative ? -weight : weight;
}

float FelicitaScale::parseWeightOunces(uint8_t* data) {
    // Ounces format: byte[2]=sign, byte[3-4]=digits before decimal, byte[5-8]=digits after decimal
    bool negative = (data[2] != 43 && data[2] == 45);

    int digit1 = data[3] - 48;
    int digit2 = data[4] - 48;
    int decimal1 = data[5] - 48;
    int decimal2 = data[6] - 48;
    int decimal3 = data[7] - 48;
    int decimal4 = data[8] - 48;

    float weight = digit1 * 10.0 + digit2 + decimal1 * 0.1 + decimal2 * 0.01 + decimal3 * 0.001 + decimal4 * 0.0001;

    return negative ? -weight : weight;
}
