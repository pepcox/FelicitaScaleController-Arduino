# Changelog

All notable changes to the FelicitaScale Arduino library will be documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.0.0/),
and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## [Unreleased]

### Planned
- Web interface example
- MQTT integration example
- Home Assistant auto-discovery
- Multiple scale support
- Data filtering/smoothing options

---

## [1.0.0] - 2026-01-06

### Added
- Initial release of FelicitaScale Arduino library
- ESP32 BLE client support for Felicita coffee scale
- Auto-discovery and connection to scale
- Real-time weight measurements (~10 updates/second)
- Battery level monitoring (0-100%)
- Tare function (reset to zero)
- Unit toggle (grams ↔ ounces)
- Event-driven callbacks for weight, connection, and battery
- `FelicitaScale.h` - Main library header
- `FelicitaScale.cpp` - Library implementation
- `BasicUsage.ino` - Simple serial monitor example
- `WithOLED.ino` - OLED display example
- Complete API documentation in README
- Quick start guide
- Hardware compatibility guide
- Troubleshooting section
- BLE protocol documentation
- MIT License

### Library Features
- **Connection Management:**
  - Auto-scan and connect
  - Manual connection by MAC address
  - Connection status monitoring
  - Disconnect handling

- **Data Reception:**
  - Weight parsing (grams and ounces)
  - Unit detection
  - Battery level parsing
  - Data validation

- **Scale Commands:**
  - Tare with proper two-command sequence
  - Unit toggle
  - Custom command support

- **Developer Experience:**
  - Callback-based event system
  - Simple, intuitive API
  - Extensive examples
  - Detailed documentation
  - Syntax highlighting support

### Hardware Support
- ESP32 DevKit V1
- ESP32-WROOM-32
- ESP32-C3
- ESP32-S3
- NodeMCU-32S
- TTGO T-Display
- All ESP32 boards with BLE

### Known Issues
- None reported yet

### Protocol Implementation
- Service UUID: `0000FFE0-0000-1000-8000-00805F9B34FB`
- Characteristic UUID: `0000FFE1-0000-1000-8000-00805F9B34FB`
- Tare sequence: CMD_TARE_PREPARE (0x43) → 200ms delay → CMD_TARE (0x54)
- Unit toggle: CMD_UNIT_TOGGLE (0x55)
- Battery mapping: Raw value 137-152 → 0-100%
- Weight parsing: Individual ASCII digit bytes (subtract 48 to get digit)

### Documentation
- Complete README with badges and navigation
- API reference with code examples
- Quick start guide for beginners
- Hardware buying guide with prices
- Troubleshooting guide
- Contributing guidelines
- MIT License
- Changelog

### Examples
- **BasicUsage:** Simple weight monitoring with serial commands
- **WithOLED:** Weight display on 128x64 OLED with battery indicator

---

## Version Guidelines

### Version Format: MAJOR.MINOR.PATCH

- **MAJOR:** Breaking changes to API
- **MINOR:** New features, backwards compatible
- **PATCH:** Bug fixes, backwards compatible

### Change Categories

- **Added:** New features
- **Changed:** Changes to existing functionality
- **Deprecated:** Features that will be removed
- **Removed:** Removed features
- **Fixed:** Bug fixes
- **Security:** Security fixes

---

## Future Roadmap

### v1.1.0 (Planned)
- [ ] Auto-reconnect feature
- [ ] Connection timeout configuration
- [ ] Data filtering/smoothing
- [ ] WiFi integration examples
- [ ] MQTT example

### v1.2.0 (Planned)
- [ ] Multiple scale support
- [ ] Scale discovery callback
- [ ] Custom scan filters
- [ ] Connection state persistence

### v2.0.0 (Future)
- [ ] Breaking: Async/await style API
- [ ] Breaking: Separate BLE manager class
- [ ] Support for other BLE scales (if protocol discovered)

---

[Unreleased]: https://github.com/yourusername/FelicitaScale-Arduino/compare/v1.0.0...HEAD
[1.0.0]: https://github.com/yourusername/FelicitaScale-Arduino/releases/tag/v1.0.0
