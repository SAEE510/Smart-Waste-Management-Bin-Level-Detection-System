# IoT-based Smart Waste Management & Bin Level Detection System

CleanGrid is a dark-themed dashboard prototype and ESP32 starter for monitoring bin fill levels and planning cleanup. The dashboard opens directly in a browser and uses simulated campus bin data.

## Run

Open `index.html` in a modern browser. Simulate readings, add a bin, acknowledge alerts, or export the activity log. The cleanup countdown starts at 14 days, updates each second, and retains its deadline in browser storage. Use **Reset 14 days** to start a new cycle.

## Architecture

`HC-SR04 → ESP32 → Wi-Fi / MQTT → dashboard + alert rules → collection staff`

The dashboard currently uses browser sample data; it is not connected to a live broker. The firmware folder contains a starter MQTT publisher. Calibrate the sensor-to-bottom distance for each bin; fill percentage is `(depth - measured distance) / depth × 100`, clamped to 0–100. Set the alert threshold to suit local collection needs.

## Wiring

| Part | ESP32 connection | Notes |
| --- | --- | --- |
| HC-SR04 VCC / GND | 5 V / GND | Mount downward inside lid |
| HC-SR04 TRIG | GPIO 5 | Trigger pulse |
| HC-SR04 ECHO | GPIO 18 through voltage divider | Reduce 5 V echo to 3.3 V |
| Optional DHT11 data | GPIO 4 | Temperature and humidity |
| Optional MQ-135 analog | GPIO 34 through conditioning | ESP32 ADC must not receive above 3.3 V |

Install ESP32 board support, PubSubClient, and DHT sensor library. Copy `firmware/secrets.example.h` to `firmware/secrets.h`, enter Wi-Fi credentials, then configure the broker, bin ID, and bin depth in the sketch. The example uses MQTT port 1883; use TLS and broker credentials for deployment.

## Validation plan

Check known fill heights at 5 cm intervals, test alert transitions, and verify recovery after Wi-Fi or broker outages. Tune placement and filtering to control false echoes. Measure battery runtime on the actual hardware before setting a service-life target. Extend to multiple bins with unique IDs and GPS coordinates, then use fill trends and route distance for pickup planning.

## Project Structure

Smart-Waste-Management-Bin-Level-Detection-System/
├── index.html                     # Dashboard page
├── styles.css                     # Dark theme and responsive layout
├── app.js                         # Dashboard behavior and cleanup countdown
├── README.md                      # Setup and project documentation
├── firmware/
│   ├── esp32_smart_bin.ino        # ESP32 sensor and MQTT publisher
│   └── secrets.example.h          # Wi-Fi credential template
└── screenshots/
    ├── smart-waste-d1.png         # Dashboard overview
    └── smart-waste-d2.png         # Bin network and recent activity
    

## Dashboard screenshots

### Overview

![CleanGrid dashboard overview](screenshots/smart-waste-d1.png)

### Bin Network and Recent Activity

![CleanGrid Bin Network and Recent Activity](screenshots/smart-waste-d2.png)
