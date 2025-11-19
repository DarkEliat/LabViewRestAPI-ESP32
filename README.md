# LabViewRestAPI-ESP32

ESP32-based servo motor control system with REST API interface, designed for integration with LabVIEW applications. The project provides remote control of a servo motor through HTTP endpoints, supporting both manual positioning and automatic oscillation modes.

## Features

- **REST API Server**: HTTP endpoints for servo control and status monitoring
- **Dual Operating Modes**:
  - **Manual Mode**: Direct position control (0-180 degrees)
  - **Auto Mode**: Automatic oscillation between min/max positions
- **WiFi Connectivity**: Automatic connection to configured WiFi network
- **System Diagnostics**: Comprehensive system information reporting
- **OTA Support**: Over-the-air firmware updates (configurable)
- **FreeRTOS Multi-Core**: HTTP server runs on dedicated core for optimal performance
- **JSON API**: RESTful interface using JSON for data exchange

## Hardware Requirements

- ESP32 development board
- Servo motor (compatible with ESP32Servo library)
- WiFi network access
- USB cable for programming

## Software Requirements

- PlatformIO IDE (recommended) or Arduino IDE
- Python 3.x (for PlatformIO)
- Git

## Installation

### 1. Clone the Repository

```bash
git clone https://github.com/DarkEliat/LabViewRestAPI-ESP32.git
cd LabViewRestAPI-ESP32
```

### 2. Configure WiFi Credentials

1. Copy the example credentials file:

   ```bash
   cp include/WiFiCredentials.h.example include/WiFiCredentials.h
   ```
2. Edit `include/WiFiCredentials.h` and add your WiFi credentials:

   ```cpp
   namespace WiFiCredentials {
       static const char* const ssid = "YourWiFiSSID";
       static const char* const password = "YourWiFiPassword";
   }
   ```

### 3. Build and Upload

Using PlatformIO:

```bash
# Build the project
pio run

# Upload to ESP32
pio run --target upload

# Monitor serial output
pio device monitor
```

## Configuration

### Servo Pin Configuration

The servo is connected to **GPIO 13** by default. To change this, modify `SERVO_PIN` in `src/ServoControl.h`:

```cpp
const int SERVO_PIN = 13;  // Change to your desired GPIO pin
```

### Servo Position Limits

Default configuration in `src/ServoControl.h`:

- **Declared Range**: 0-180 degrees
- **Available Range**: 0-178 degrees (hardware limits)
- **Movement Step**: 3 degrees per increment
- **Increment Delay**: 30ms
- **Decrement Delay**: 60ms (2x increment delay)

### OTA Configuration (Optional)

To enable Over-The-Air updates:

1. Uncomment OTA initialization in `src/main.cpp`:

   ```cpp
   initializeOTA();
   ArduinoOTA.handle();  // Handle OTA updates
   ```
2. Configure OTA settings in `platformio.ini`:

   ```ini
   upload_protocol = espota
   upload_port = esp32-servo.local
   ```

## API Documentation

### Base URL

```
http://<ESP32_IP_ADDRESS>
```

The ESP32 IP address is displayed in the serial monitor after WiFi connection.

### Endpoints

#### GET /status

Retrieves the current servo status.

**Response:**

```json
{
  "status": {
    "mode": "manual",
    "position": 90
  }
}
```

**Response Fields:**

- `mode`: Operating mode (`"manual"` or `"auto"`)
- `position`: Current servo position (0-180 degrees)

#### POST /actuator

Sets the servo mode and position.

**Request Body:**

```json
{
  "status": {
    "mode": "manual",
    "position": 90
  }
}
```

**Request Fields:**

- `mode` (required): Operating mode - `"manual"` or `"auto"` (case-insensitive)
- `position` (required): Target position (0-180 degrees, integers only)

**Response (Success):**

```json
{
  "response": "OK"
}
```

**Response (Error):**

```json
{
  "response": "ERROR_<DESCRIPTION>"
}
```

**Error Codes:**

- `ERROR_REQUEST_BODY_CANNOT_BE_EMPTY`: Request body is missing
- `ERROR_REQUEST_MUST_CONTAIN_STATUS_OBJECT`: Missing `status` object
- `ERROR_STATUS_OBJECT_MUST_CONTAIN_MODE_AND_POSITION_FIELDS`: Missing required fields
- `ERROR_POSITION_FIELD_MUST_BE_INT_BETWEEN_0_AND_180`: Invalid position value
- `ERROR_BAD_MODE`: Invalid mode value (must be "manual" or "auto")

**Important Notes:**

- Position changes are only applied when switching to or already in `"manual"` mode
- Setting mode to `"auto"` starts automatic oscillation
- Position must be an integer between 0 and 180

## Usage Examples

### Using cURL

**Get Status:**

```bash
curl http://192.168.0.13/status
```

**Set Manual Position:**

```bash
curl -X POST http://192.168.0.13/actuator \
  -H "Content-Type: application/json" \
  -d '{"status":{"mode":"manual","position":90}}'
```

**Enable Auto Mode:**

```bash
curl -X POST http://192.168.0.13/actuator \
  -H "Content-Type: application/json" \
  -d '{"status":{"mode":"auto","position":0}}'
```

### Using Postman

A Postman collection is included in `postman_collection.json`. Import it into Postman for easy API testing.

## Project Structure

```
LabViewRestAPI-ESP32/
├── include/                 # Header files
│   ├── AutoModeParameters.h # Auto mode configuration
│   ├── SerialMonitor.h      # Serial communication utilities
│   ├── ServoStatus.h        # Servo status structure
│   ├── StringConversions.h  # String utility functions
│   ├── SystemDiagnostics.h  # System diagnostics header
│   ├── WiFiConnection.h     # WiFi connection management
│   ├── WiFiCredentials.h   # WiFi credentials (user-provided)
│   └── WiFiCredentials.h.example
├── src/                     # Source files
│   ├── main.cpp            # Main application entry point
│   ├── OTAFirmwareUpdate.h # OTA update functionality
│   ├── ServoControl.h      # Servo motor control
│   ├── SystemDiagnostics.cpp # System diagnostics implementation
│   └── WebServerRestAPI.h  # REST API server implementation
├── platformio.ini          # PlatformIO configuration
├── postman_collection.json  # Postman API collection
└── README.md               # This file
```

## System Diagnostics

On startup, the ESP32 outputs comprehensive system information to the serial monitor:

- **Chip Information**: Model, revision, cores, WiFi/BT/BLE support
- **Memory**: Heap usage (free, total, minimum)
- **Flash**: Size, speed, mode, JEDEC ID
- **MAC Addresses**: Station and SoftAP MAC addresses
- **Network Information**: SSID, BSSID, channel, RSSI, IP configuration (after WiFi connection)

Serial monitor baud rate: **115200**

## Operating Modes

### Manual Mode

- Direct position control via API
- Position can be set to any value between 0-180 degrees
- Servo moves immediately to the specified position

### Auto Mode

- Automatic oscillation between minimum (0°) and maximum (178°) positions
- Movement direction reverses at limits
- Step size: 3 degrees per movement
- Frequency controlled by loop execution speed
- Position changes are ignored in auto mode

## Architecture

- **Multi-Core Processing**: HTTP server runs on Core 0 (WiFi core), main loop on Core 1
- **FreeRTOS Tasks**: HTTP handling in dedicated task for non-blocking operation
- **Modular Design**: Separated concerns (WiFi, Servo, API, Diagnostics)
- **Error Handling**: Comprehensive validation and error reporting

## Dependencies

- **ESP32Servo** (^0.13.0): Servo motor control
- **ArduinoJson** (^6.21.5): JSON parsing and generation
- **ArduinoOTA** (built-in): Over-the-air updates
- **ESPmDNS** (built-in): mDNS responder for OTA

## Troubleshooting

### WiFi Connection Issues

- Verify credentials in `WiFiCredentials.h`
- Check WiFi signal strength
- Ensure 2.4GHz network (ESP32 doesn't support 5GHz)
- Check serial monitor for connection status

### Servo Not Moving

- Verify servo is connected to GPIO 13 (or configured pin)
- Check power supply (servo may need external power)
- Verify position values are within 0-180 range
- Check serial monitor for error messages

### API Not Responding

- Verify ESP32 IP address from serial monitor
- Check network connectivity (ping ESP32)
- Ensure HTTP server task is running (check serial output)
- Verify request format matches API documentation

## Author

DarkEliat

## Version History

- **v0.1.0**: Current release with REST API, dual modes, and diagnostics
- **v0.0.1**: Initial release
- **v0.0.0**: Project initialization
