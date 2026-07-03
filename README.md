# Smart FloodGuard: Flood Monitoring and Automated Barrier Deployment System Using ESP32

## 1. Project Overview

This project is an IoT-based flood monitoring and mitigation system that detects rising water levels and automatically deploys a safety barrier.

The system uses:

- Ultrasonic sensors to measure water level (distance to water surface)
- ESP32 to process sensor data and classify flood risk
- Servo motor connected with a mechanical lever to deploy barrier
- Buzzer for local audible warning
- Relay output for additional external warning/control
- OLED display for on-site monitoring
- Blynk cloud app for remote live monitoring

The key operating concept is simple:

When flood water rises and level crosses danger threshold, barrier should deploy automatically.

## 2. Problem Statement

Flooding can block roads and create dangerous conditions in a short time. Manual warning systems are often late. This project provides an automatic early warning and response mechanism by combining sensing, decision-making, alerting, and physical mitigation.

## 3. Objectives

- Measure water level continuously
- Detect flood-risk conditions in real time
- Alert nearby people using buzzer
- Deploy physical barrier using servo + lever mechanism
- Display status on local screen and IoT dashboard
- Provide low-cost, scalable implementation for smart infrastructure

## 4. Major Components

### 4.1 Controller

- ESP32-S3 (Wi-Fi-enabled microcontroller)

### 4.2 Sensors

- HC-SR04 Ultrasonic Sensor A
- HC-SR04 Ultrasonic Sensor B
- Soil/Moisture Digital Sensor

### 4.3 Actuators and Alerts

- Servo motor (barrier actuation)
- Mechanical lever linked to barrier
- Active buzzer (audio alert)
- Relay module (external control)

### 4.4 Display and IoT

- OLED 128x64 (I2C, address 0x3C)
- Blynk mobile/cloud dashboard

## 5. Working Principle

### 5.1 Sensing

Each ultrasonic sensor sends pulse and measures echo time. The code converts pulse time into distance (cm). Lower distance means water is closer to sensor, so water level is higher.

The project uses multiple samples and median filtering to reduce noisy readings.

### 5.2 Decision Logic

The ESP32 compares measured distances with thresholds and assigns a flood level:

- Safe
- Warning
- Danger
- Critical

In current code logic, deployment decision is made when flood level is Danger or Critical.

### 5.3 Barrier Deployment

If flood risk is high:

- Servo rotates to deploy position (90 degrees)
- Lever mechanism lowers/deploys the barrier

If risk goes down:

- Servo returns to standby position (0 degrees)
- Barrier resets to ready mode

### 5.4 Alert and Signaling

When in high-risk state, buzzer beeps periodically.

Relay output can be used for:

- External siren/light
- Motor control circuitry
- Additional emergency signaling hardware

### 5.5 Monitoring and Display

System information is shown in two places:

- Local OLED display:
  - Distance A and B
  - Moisture status
  - Barrier status (READY or DEPLOYED)
  - Flood level
- IoT dashboard (Blynk):
  - Sensor distances
  - Moisture/barrier/flood-level telemetry

## 6. Functional Flow

1. System reads ultrasonic and moisture inputs repeatedly
2. ESP32 computes flood risk level
3. If level reaches danger range, barrier deploy command is issued
4. Buzzer alert turns on (beeping mode)
5. OLED and Blynk show live state
6. If water level recovers, barrier retracts and buzzer stops

## 7. Pin Mapping (From Sketch)

- TRIG_A: GPIO 26
- ECHO_A: GPIO 25
- TRIG_B: GPIO 14
- ECHO_B: GPIO 27
- SERVO_PIN: GPIO 13
- BUZZER_PIN: GPIO 12
- MOISTURE_PIN: GPIO 33
- RELAY_PIN: GPIO 32
- OLED SDA: GPIO 21
- OLED SCL: GPIO 22

## 8. Circuit Connection Diagram (Text + Table)

### 8.1 Simple Text Diagram

```text
                    +---------------------------+
                    |         ESP32-S3          |
                    |                           |
HC-SR04 A TRIG  ----| GPIO26                    |
HC-SR04 A ECHO  ----| GPIO25 (via level shift)  |
HC-SR04 B TRIG  ----| GPIO14                    |
HC-SR04 B ECHO  ----| GPIO27 (via level shift)  |
Servo Signal     ---| GPIO13                    |
Buzzer Signal    ---| GPIO12                    |
Moisture Digital ---| GPIO33                    |
Relay IN         ---| GPIO32                    |
OLED SDA         ---| GPIO21                    |
OLED SCL         ---| GPIO22                    |
                    +---------------------------+

Power Notes:
- ESP32 logic: 3.3V
- Servo/Relay/HC-SR04: 5V (recommended separate stable 5V rail)
- All grounds must be connected together (common GND)
```

### 8.2 Connection Table

| Module / Device | Module Pin       | ESP32 Pin | Supply     | Notes                                    |
| --------------- | ---------------- | --------- | ---------- | ---------------------------------------- |
| Ultrasonic A    | TRIG             | GPIO26    | 5V         | Trigger output from ESP32                |
| Ultrasonic A    | ECHO             | GPIO25    | 5V         | Use level shifter or resistor divider    |
| Ultrasonic B    | TRIG             | GPIO14    | 5V         | Trigger output from ESP32                |
| Ultrasonic B    | ECHO             | GPIO27    | 5V         | Use level shifter or resistor divider    |
| Servo Motor     | SIGNAL           | GPIO13    | 5V         | Connected to barrier lever mechanism     |
| Buzzer          | SIGNAL           | GPIO12    | 5V         | Use transistor/MOSFET if current is high |
| Moisture Sensor | DO (Digital Out) | GPIO33    | Module VCC | Active state is LOW in code              |
| Relay Module    | IN               | GPIO32    | 5V         | Drives external alarm/load               |
| OLED Display    | SDA              | GPIO21    | 3.3V       | I2C data line                            |
| OLED Display    | SCL              | GPIO22    | 3.3V       | I2C clock line                           |
| All Devices     | GND              | ESP32 GND | Common     | Mandatory common ground                  |

### 8.3 Quick Wiring Safety Checklist

1. Do not connect 5V echo directly to ESP32 GPIO pins.
2. Keep servo power and logic wiring short and stable.
3. Use a separate 5V supply for servo/relay if brownout occurs.
4. Always verify common ground between all modules.

## 9. Software Stack

- Arduino framework for ESP32
- Libraries used:
  - WiFi.h
  - WiFiClient.h
  - BlynkSimpleEsp32.h
  - Wire.h
  - Adafruit_GFX.h
  - Adafruit_SSD1306.h
  - ESP32Servo.h

## 10. Setup Instructions

1. Open project in Arduino IDE or PlatformIO
2. Install required ESP32 board package
3. Install all required libraries
4. Update Wi-Fi credentials in code
5. Update Blynk token/template values in code
6. Connect hardware as per pin mapping
7. Upload sketch to ESP32-S3
8. Open Serial Monitor for debug logs
9. Verify OLED output and Blynk values

## 11. Safety and Hardware Notes

- ESP32 GPIO is not 5V tolerant; protect ultrasonic ECHO lines with voltage divider or level shifter
- Use separate stable 5V supply for servo and relay if needed
- Keep common ground between ESP32 and external supply
- For outdoor deployment, use waterproof casing and proper insulation

## 12. Advantages

- Real-time flood monitoring
- Automatic barrier action without manual intervention
- Local plus remote monitoring
- Low-cost and expandable architecture
- Useful for roads, underpasses, campuses, and river-side zones

## 13. Limitations

- Sensor accuracy can be affected by turbulence/debris
- Wi-Fi dependency for remote notification
- Mechanical barrier needs maintenance
- Requires backup power for uninterrupted operation

## 14. Future Improvements

- Add rainfall intensity sensor and flow sensor
- Add GSM/LoRa fallback communication
- Add battery/solar backup
- Add camera and AI-based visual flood validation
- Add data logging and predictive analytics

## 15. Suggested Project Title Variants

- Smart FloodGuard: IoT Flood Monitoring and Automatic Barrier Control
- ESP32-Based Flood Monitoring and Auto Barrier Mitigation System
- Real-Time Flood Detection and Automated Road Barrier System

## 16. Conclusion

This project combines sensing, control, and IoT communication to deliver a complete flood response prototype. It not only detects risk but also performs immediate physical mitigation by deploying a barrier, while informing users through buzzer, display, and remote dashboard.
