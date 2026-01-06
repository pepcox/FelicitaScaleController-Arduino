# Contributing to FelicitaScale Arduino Library

Thank you for considering contributing to the FelicitaScale Arduino library! 🎉

## How Can I Contribute?

### 🐛 Reporting Bugs

Before creating bug reports, please check the existing issues to avoid duplicates.

When reporting bugs, please include:
- **Description:** Clear description of the issue
- **Steps to reproduce:** How to trigger the bug
- **Expected behavior:** What should happen
- **Actual behavior:** What actually happens
- **Hardware:** ESP32 board model
- **Software:** Arduino IDE version, ESP32 board package version
- **Code:** Minimal code example that reproduces the issue
- **Serial output:** Relevant error messages or logs

### 💡 Suggesting Enhancements

Enhancement suggestions are welcome! Please include:
- **Use case:** What problem does this solve?
- **Proposed solution:** How would it work?
- **Alternatives:** Other ways to solve the problem
- **Examples:** Code examples of how it would be used

### 🔧 Pull Requests

1. **Fork** the repository
2. **Create** a new branch: `git checkout -b feature/amazing-feature`
3. **Make** your changes
4. **Test** thoroughly on real hardware
5. **Commit** with clear messages: `git commit -m 'Add amazing feature'`
6. **Push** to your fork: `git push origin feature/amazing-feature`
7. **Open** a Pull Request

### Code Style Guidelines

#### C++ Code
- Use **4 spaces** for indentation (not tabs)
- Follow Arduino library style guide
- Use descriptive variable names
- Add comments for complex logic
- Keep functions focused and small

**Example:**
```cpp
// Good
bool FelicitaScale::connectToDevice(String macAddress) {
    if (macAddress.length() != 17) {
        return false;
    }
    // Connection logic here
}

// Bad
bool FelicitaScale::c(String m){if(m.length()!=17)return false;} // confusing
```

#### Comments
- Use `//` for single-line comments
- Use `/** */` for function documentation
- Explain **why**, not just **what**

**Example:**
```cpp
/**
 * Tare the scale (reset to zero)
 * Sends prepare command (0x43) followed by tare command (0x54) after 200ms delay
 * The delay is required by the scale's firmware
 */
bool tare() {
    // Send prepare command first
    writeCommand(CMD_TARE_PREPARE);

    // Wait 200ms as required by protocol
    tareCommandTime = millis();
    tarePreparesent = true;

    return true;
}
```

#### File Headers
Include license header in new files:
```cpp
/**
 * FelicitaScale Arduino Library
 *
 * Copyright (c) 2026 Pepcox
 * Licensed under MIT License
 */
```

### Testing

Before submitting a PR, please test:

1. **Compile test:** Code compiles without errors/warnings
   ```bash
   arduino-cli compile --fqbn esp32:esp32:esp32 examples/BasicUsage
   ```

2. **Hardware test:** Works on real ESP32 + Felicita scale
   - Connection works
   - Weight readings accurate
   - Battery reporting works
   - Tare function works
   - Unit toggle works

3. **Memory test:** No memory leaks
   - Monitor free heap over time
   - Test long-running sessions (1+ hour)

4. **Edge cases:**
   - Rapid connect/disconnect cycles
   - Scale out of range
   - Scale powered off during connection
   - Multiple tare commands quickly

### Documentation

Update documentation when adding features:

- **README.md:** Update if adding public API
- **Examples:** Add example sketch if relevant
- **Comments:** Document all public functions
- **CHANGELOG:** Add entry (see format below)

### Commit Messages

Use clear, descriptive commit messages:

**Good:**
```
Add auto-reconnect feature when scale disconnects

- Implemented reconnection logic in onDisconnect callback
- Added reconnectDelay parameter (default 2000ms)
- Updated BasicUsage example with reconnect demo
- Added documentation in README
```

**Bad:**
```
fix bug
update code
stuff
```

### Types of Contributions

We welcome:

#### Features
- New scale commands (if discovered in protocol)
- Additional connection modes
- Data filtering/smoothing
- Auto-calibration features
- Integration helpers (MQTT, HTTP, etc.)

#### Bug Fixes
- Connection issues
- Memory leaks
- Parsing errors
- Timing problems

#### Documentation
- Improved examples
- Better API documentation
- Tutorial articles
- Troubleshooting guides
- Hardware compatibility notes

#### Testing
- Additional hardware tests
- Edge case discovery
- Performance benchmarks
- Power consumption analysis

#### Examples
- OLED/LCD display examples
- Web server integration
- MQTT/IoT examples
- Home automation examples
- Data logging examples

## Development Setup

### Requirements
- Arduino IDE 1.8.13+ or Arduino CLI
- ESP32 board package 2.0.0+
- ESP32 development board
- Felicita coffee scale

### Local Setup

1. Clone the repository:
   ```bash
   git clone https://github.com/yourusername/FelicitaScale-Arduino.git
   cd FelicitaScale-Arduino
   ```

2. Create symlink to Arduino libraries folder:
   ```bash
   # Mac/Linux
   ln -s $(pwd) ~/Documents/Arduino/libraries/FelicitaScale

   # Windows
   mklink /D "%USERPROFILE%\Documents\Arduino\libraries\FelicitaScale" "%CD%"
   ```

3. Open Arduino IDE and load an example:
   ```
   File → Examples → FelicitaScale → BasicUsage
   ```

4. Make changes and test immediately

### Debugging

Enable debug output in your sketch:
```cpp
void setup() {
    Serial.begin(115200);
    Serial.setDebugOutput(true);  // Enable ESP32 debug

    scale.begin();
    // ... rest of setup
}
```

Monitor BLE events:
```cpp
void onConnectionChanged(bool connected) {
    Serial.print("Connection changed: ");
    Serial.println(connected ? "CONNECTED" : "DISCONNECTED");
    Serial.print("Free heap: ");
    Serial.println(ESP.getFreeHeap());
}
```

## Release Process

Maintainers will:

1. Update version in `library.properties`
2. Update CHANGELOG.md
3. Create git tag: `git tag v1.x.x`
4. Push tag: `git push origin v1.x.x`
5. Create GitHub release
6. Submit to Arduino Library Manager (if applicable)

## Code of Conduct

### Our Standards

- Be respectful and inclusive
- Accept constructive criticism gracefully
- Focus on what's best for the community
- Show empathy towards others

### Unacceptable Behavior

- Harassment or discriminatory language
- Personal attacks
- Trolling or insulting comments
- Publishing others' private information

## Questions?

- **General questions:** Open a [GitHub Discussion](https://github.com/yourusername/FelicitaScale-Arduino/discussions)
- **Bug reports:** Open a [GitHub Issue](https://github.com/yourusername/FelicitaScale-Arduino/issues)
- **Feature requests:** Open a [GitHub Issue](https://github.com/yourusername/FelicitaScale-Arduino/issues) with "enhancement" label

## Recognition

Contributors will be:
- Listed in release notes
- Mentioned in README acknowledgments
- Credited in commit history

Thank you for contributing! ☕🎉
