# Step 2 — Working Principle of Sensors

## 1. Objective

To understand the operating principles of the sensors used in the IoT-based air quality monitoring system and identify the environmental parameters measured by each sensor.

## 2. MQ-135 Gas Sensor

The MQ-135 is a semiconductor-based gas sensor containing a tin dioxide (SnO₂) sensing element.

When exposed to different gases, the electrical resistance of the sensing element changes. This variation produces a corresponding change in the output voltage, which can be read by the ESP32 through its analog input.

The sensor responds to multiple gases, including ammonia, nitrogen oxides and benzene-related compounds.

**Output:** Analog voltage representing gas-sensitive response.

## 3. PMS5003 / SDS011 Particulate Matter Sensor

The PMS5003 and SDS011 use the laser scattering principle to detect airborne particulate matter.

Air containing suspended particles enters the sensor. A laser illuminates the particles, and the scattered light is detected by an internal photodetector.

The sensor processes the detected signals and calculates particulate matter concentrations.

The readings are transmitted to the ESP32 using UART serial communication.

**Outputs:**
- PM2.5 concentration (µg/m³).
- PM10 concentration (µg/m³).

## 4. DHT22 Temperature and Humidity Sensor

The DHT22 measures ambient temperature and relative humidity.

It uses a capacitive humidity sensing element and an internal temperature sensing element. The internal electronics process the measurements and transmit digital data to the ESP32.

**Outputs:**
- Temperature (°C).
- Relative humidity (%).

These measurements provide environmental context for interpreting air quality readings.

## 5. Sensor Integration

The three sensors contribute different measurements to the overall pollution profile.

| Sensor | Parameter | Output Type |
|---|---|---|
| MQ-135 | Gas-sensitive response | Analog |
| PMS5003 / SDS011 | PM2.5 and PM10 | UART |
| DHT22 | Temperature and humidity | Digital |

The ESP32 collects the sensor outputs and prepares them for wireless transmission to the MQTT broker and monitoring dashboard.

## 6. Expected Outcome

Understanding the operating principles, measurement capabilities and communication methods of all three sensors before hardware integration.

## 7. Status

Sensor working principles studied and documented. Physical sensor integration and testing will be performed in subsequent implementation steps.