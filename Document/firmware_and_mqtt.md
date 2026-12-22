# Step 4 — Firmware Development and MQTT Communication

## Objective
To develop ESP32 firmware for collecting sensor readings, processing air-quality conditions and transmitting data to an MQTT broker.

## Implementation

The ESP32 was programmed using Arduino C++ to collect data from the MQ-135, DHT22 and virtual SDS011 sensor.

### 1. Sensor Data Acquisition
- MQ-135 collects analog gas sensor readings.
- DHT22 measures temperature and humidity.
- SDS011 communicates with ESP32 through UART and provides PM2.5 and PM10 readings.

### 2. Wi-Fi Connectivity
The ESP32 connects to the Wokwi-GUEST Wi-Fi network to establish internet connectivity.

### 3. MQTT Communication
The EMQX public MQTT broker was configured using:

- Broker: broker.emqx.io
- Port: 1883
- Protocol: MQTT
- Topic: airquality/node1/data

### 4. Data Processing
The ESP32 processes particulate matter readings and classifies air quality using demonstration thresholds:

| Condition | PM2.5 | PM10 |
|---|---:|---:|
| GOOD | ≤ 30 | ≤ 50 |
| MODERATE | ≤ 60 | ≤ 100 |
| POOR | Above moderate limits | Above moderate limits |

The RGB LED indicates the classification:
- Green: GOOD
- Yellow: MODERATE
- Red: POOR

### 5. JSON Data Transmission
Sensor readings are packaged into JSON format containing:
- Temperature
- Humidity
- MQ-135 gas reading
- PM2.5
- PM10
- Air-quality status

Example:

    {
      "temp": 24.0,
      "hum": 40.0,
      "gas": 3628,
      "pm25": 35.0,
      "pm10": 52.5,
      "status": "MODERATE"
    }

### 6. MQTT Verification
MQTTX Desktop was used as an MQTT subscriber to verify successful data transmission.

The ESP32 successfully connected to the EMQX broker and published sensor data to the configured topic.

## Testing Results

- Wi-Fi connection established successfully.
- MQTT broker connection established successfully.
- Sensor readings received and processed.
- GOOD, MODERATE and POOR classifications verified.
- RGB LED status indication verified.
- JSON messages successfully published and received through MQTTX.

## Simulation Limitations

The project was implemented using Wokwi simulation. Sensor readings, including SDS011 particulate matter values, are simulated and are not actual environmental measurements. The MQ-135 output is an analog simulation reading and is not a calibrated gas concentration.

## Conclusion

ESP32 firmware development and MQTT communication were successfully implemented. Sensor readings are collected, processed, classified and transmitted to the EMQX broker in JSON format, establishing the communication foundation for the monitoring dashboard.