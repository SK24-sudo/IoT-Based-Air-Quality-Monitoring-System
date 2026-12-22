# Step 1 — Architecture & System Design

## 1. Objective

To design an IoT-based air quality monitoring architecture capable of collecting environmental data, transmitting it through Wi-Fi, visualizing it on a cloud-connected dashboard, and generating alerts when pollution levels exceed predefined thresholds.

## 2. System Architecture

The system follows the architecture:

**Sensors → ESP32 → Wi-Fi → MQTT Broker → Node-RED Dashboard → Alerts**

## 3. Hardware Components

| Component | Purpose |
|---|---|
| ESP32 | Main microcontroller for sensor data acquisition and wireless communication |
| MQ-135 | Detects changes in air quality through gas-sensitive measurements |
| PMS5003 / SDS011 | Measures PM2.5 and PM10 particulate concentrations |
| DHT22 | Measures temperature and relative humidity |
| 5V Power Supply | Provides power to the system |

## 4. Software and Communication Technologies

| Technology | Purpose |
|---|---|
| Arduino IDE | ESP32 programming |
| Wi-Fi | Wireless connectivity |
| MQTT | Sensor data transmission |
| Mosquitto | MQTT message broker |
| Node-RED | Data processing and dashboard development |

## 5. Working Principle

1. Environmental sensors collect air quality and atmospheric data.
2. ESP32 reads the sensor outputs.
3. ESP32 connects to Wi-Fi and publishes sensor readings using MQTT.
4. Mosquitto MQTT Broker receives the transmitted data.
5. Node-RED subscribes to MQTT topics and processes incoming readings.
6. The dashboard displays air quality parameters using gauges, charts and indicators.
7. An alert mechanism notifies users when predefined pollution thresholds are exceeded.

## 6. Expected Output

- Monitoring of gas-sensitive air quality readings.
- PM2.5 and PM10 concentration monitoring.
- Temperature and humidity monitoring.
- Wireless sensor data transmission.
- Real-time dashboard visualization.
- Pollution threshold detection and alerts.

## 7. Architecture Status

System architecture and technology selection completed. Hardware integration, communication testing, dashboard development and alert implementation will be performed in subsequent steps.