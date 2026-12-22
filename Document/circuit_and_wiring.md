# Step 3 — Circuit Design and Wiring Connections

## 1. Objective
To design and simulate the circuit connections between the ESP32 and environmental sensors for the IoT-based Air Quality and Pollution Monitoring System.

## 2. Components Used
- ESP32 microcontroller
- MQ-135 gas sensor
- DHT22 temperature and humidity sensor
- Custom simulated SDS011 particulate matter sensor
- RGB LED
- 220Ω resistors

## 3. Pin Connections

| Component | ESP32 GPIO |
|---|---|
| MQ-135 Analog Output | GPIO 34 |
| DHT22 Data | GPIO 4 |
| SDS011 TX | GPIO 16 |
| SDS011 RX | GPIO 17 |
| RGB LED Red | GPIO 25 |
| RGB LED Green | GPIO 26 |
| RGB LED Blue | GPIO 27 |

Each RGB LED channel uses an individual 220Ω current-limiting resistor.

## 4. Circuit Implementation

The ESP32 acts as the central controller. The MQ-135 and DHT22 provide environmental sensor inputs, while the simulated SDS011 communicates with the ESP32 through UART.

The RGB LED provides visual feedback based on the particulate matter readings.

## 5. Sensor Communication

The SDS011 simulation transmits PM2.5 and PM10 readings through UART at 9600 baud.

The ESP32 receives and processes these readings to determine the air-quality status.

## 6. Air Quality Indication

The RGB LED indicates the following conditions:

- Green: Good air quality
- Yellow: Moderate air quality
- Red: Poor air quality

The LED status is controlled programmatically using the particulate matter readings.

## 7. Testing and Observations

The Wokwi simulation was executed successfully.

Example observed output:

- PM2.5: 6.10 µg/m³
- PM10: 9.40 µg/m³
- Air Quality Status: GOOD
- RGB LED: Green

The Serial Monitor displayed the particulate matter readings and corresponding air-quality status.

## 8. Simulation Limitations

The implementation uses simulated sensor readings rather than physical hardware measurements. The custom SDS011 component generates simulated particulate matter data for testing UART communication and air-quality classification.

## 9. Conclusion

The circuit design and sensor communication were successfully simulated using Wokwi. The ESP32 received particulate matter readings, processed the values, and controlled the RGB LED to indicate the corresponding air-quality condition.