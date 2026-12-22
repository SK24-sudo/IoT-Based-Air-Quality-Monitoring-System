# IoT-Based Air Quality & Pollution Monitoring System 🌍

An IoT-based environmental monitoring prototype designed to collect, process, visualize and analyze air-quality parameters using ESP32, MQTT, Node-RED and cloud technologies.

## 🎯 Project Objective

The objective is to develop an affordable and scalable air-quality monitoring solution that provides real-time environmental readings, pollution classification and automated alerts.

## ⚙️ Technologies Used

- ESP32 – Microcontroller and firmware.
- MQ-135 – Gas sensor response monitoring.
- SDS011 – Particulate matter monitoring.
- DHT22 – Temperature and humidity monitoring.
- Wokwi – Hardware simulation.
- MQTT / EMQX – Wireless data communication.
- MQTTX – MQTT message verification.
- Node-RED – Data processing and dashboard.
- ThingSpeak – Cloud data storage.
- MATLAB – Data analytics.
- Gmail SMTP – Email notifications.

## 🏗️ System Architecture

Sensors → ESP32 → Wi-Fi → MQTT Broker → Node-RED → Dashboard / Alerts

ThingSpeak is integrated for cloud-based data storage and MATLAB analysis.

## 🚀 Implemented Features

- ESP32-based sensor data acquisition.
- Custom UART-based SDS011 simulation.
- MQTT communication and JSON data transmission.
- Real-time Node-RED dashboard.
- Sensor readings through gauges and charts.
- ThingSpeak cloud integration.
- MATLAB statistical analysis.
- Email pollution notifications.
- RGB LED-based air-quality indication.
- PM2.5 and PM10 sub-index calculations.
- Estimated AQI classification.

## 📊 AQI Analytics

The system calculates PM2.5 and PM10 sub-indices using concentration breakpoints and determines an estimated PM-based AQI.

The result is displayed on the Node-RED dashboard.

## 🧪 Implementation and Testing

The prototype was developed and tested using Wokwi simulation due to the unavailability of physical sensor hardware.

MQTT communication, dashboard visualization, cloud integration, analytics and alert generation were demonstrated.

## 🔮 Future Scope

- Physical sensor deployment.
- Multiple ESP32 monitoring nodes.
- Campus-level and city-level monitoring.
- Geographical pollution visualization.
- Machine-learning-based pollution forecasting.
- Citizen-facing mobile applications.

## 🎥 Project Demonstration

Demo Video: [INSERT VIDEO LINK]

Wokwi Simulation: [INSERT WOKWI LINK]

## 📁 Repository Contents

- `code/` – Firmware, custom sensor simulation and Node-RED implementation.
- `document/` – Ten-step project documentation.
- `evidence/` – Screenshots and demonstration recordings.

## 🙏 Acknowledgement

I sincerely thank my mentor, Umesh Yadav, for his guidance and for providing this meaningful project opportunity.

This project helped me strengthen my technical skills and confidence in applying IoT concepts practically.

---

**Note:** This is a simulated prototype. Physical sensor calibration, outdoor deployment and multi-node implementation are proposed future enhancements.