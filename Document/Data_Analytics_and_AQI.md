# Step 9 — Data Analytics & AQI Classification

## 1. Objective

To process particulate matter sensor readings and calculate an estimated Air Quality Index (AQI) to classify pollution levels into understandable categories.

## 2. AQI Calculation

The AQI sub-index is calculated using the following formula:

AQI = [(IHI - ILO) × (C - BLO) / (BHI - BLO)] + ILO

Where:

- C = Measured pollutant concentration.
- BLO = Lower concentration breakpoint.
- BHI = Upper concentration breakpoint.
- ILO = Lower AQI breakpoint.
- IHI = Upper AQI breakpoint.

Separate sub-indices are calculated for PM2.5 and PM10.

The higher of the two sub-indices is selected as the estimated AQI.

## 3. AQI Classification

The project uses the following Indian AQI categories:

| AQI Range | Category |
|---|---|
| 0–50 | Good |
| 51–100 | Satisfactory |
| 101–200 | Moderately Polluted |
| 201–300 | Poor |
| 301–400 | Very Poor |
| 401–500 | Severe |

## 4. Implementation

AQI calculation is implemented using a Node-RED Function node named `Calculate AQI`.

The processing workflow is:

1. Receive sensor readings through MQTT.
2. Extract PM2.5 and PM10 values.
3. Calculate individual pollutant sub-indices.
4. Determine the estimated AQI using the higher sub-index.
5. Classify the AQI into an appropriate category.
6. Send the calculated results to the Debug panel and dashboard.

A separate Function node formats the AQI result for display through a Dashboard Text widget.

## 5. Dashboard Output

The dashboard displays:

- PM2.5 concentration.
- PM10 concentration.
- Estimated AQI.
- AQI classification.

This allows users to understand the current pollution level through numerical readings and category labels.

## 6. Implementation Limitations

- Sensor readings are generated through Wokwi simulation.
- The calculated value represents an estimated PM-based AQI, not an official overall CPCB AQI.
- Official AQI calculation requires additional pollutant parameters, appropriate averaging periods and data-validity requirements.
- Physical sensor calibration has not been performed.

## 7. Conclusion

The system successfully processes simulated particulate matter readings, calculates PM2.5 and PM10 sub-indices, determines an estimated AQI and displays the classification on the Node-RED dashboard.

This provides an understandable representation of pollution levels and completes the data analytics and AQI classification stage.