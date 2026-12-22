# Step 8 — Enclosure, Placement & Calibration

## 1. Objective
To define a suitable protective enclosure, sensor placement guidelines, calibration methodology and maintenance practices for the IoT-Based Air Quality and Pollution Monitoring System.

## 2. Sensor Enclosure Design

The proposed system uses an IP65-rated protective enclosure for outdoor deployment.

The enclosure design includes:
- Weather-resistant casing to protect electronic components.
- Ventilated openings covered with protective filter mesh.
- Proper airflow access for environmental sensors.
- Protection against dust, water splashes and environmental exposure.
- Unobstructed inlet and outlet openings for the particulate matter sensor.

The enclosure must protect the electronics without restricting the air circulation required for accurate measurements.

## 3. Sensor Placement

The following guidelines are proposed for outdoor installation:

| Parameter | Recommended Guideline |
|---|---|
| Installation height | 1.5–2 metres above ground |
| Location | Open and ventilated area |
| Sunlight | Avoid direct sunlight |
| Rain protection | Prevent direct exposure to rainfall |
| Airflow | Keep sensor openings unobstructed |
| Surroundings | Avoid enclosed corners and major obstructions |

Proper placement helps reduce environmental interference and improves the reliability of air-quality monitoring.

## 4. Calibration Methodology

Calibration improves measurement reliability by comparing sensor readings against suitable reference instruments.

The proposed calibration procedure is:

1. Place the IoT monitoring system near a trusted reference instrument.
2. Collect readings from both systems under similar environmental conditions.
3. Compare the sensor readings with reference measurements.
4. Calculate the difference between the readings.
5. Apply appropriate calibration offsets in the firmware.
6. Repeat the comparison to evaluate the corrected readings.

The correction formula is:

**Corrected Reading = Raw Reading + Calibration Offset**

Different sensors require suitable reference instruments:

- MQ-135: Compare against an appropriate reference gas-monitoring instrument.
- SDS011: Compare PM2.5 and PM10 readings against a reference particulate matter monitor.
- DHT22: Compare temperature and humidity against a reference instrument.

No physical calibration offsets have been applied because the current implementation uses simulated sensor readings.

## 5. Maintenance

The proposed maintenance activities include:

- Regular inspection of the protective enclosure.
- Cleaning the particulate sensor inlet and outlet.
- Checking the filter mesh for dust accumulation.
- Inspecting wiring and power connections.
- Periodically comparing sensor readings with reference instruments.

The filter should be inspected regularly and cleaned according to its condition and the sensor manufacturer's recommendations.

## 6. Implementation Status and Limitations

The enclosure design, sensor placement and calibration methodology have been documented as part of the proposed outdoor deployment design.

The current project is implemented and demonstrated using Wokwi simulation because physical sensor hardware is unavailable.

Therefore:
- Physical enclosure installation has not been performed.
- Outdoor sensor placement has not been tested.
- Reference-device calibration has not been performed.
- Calibration offsets have not been experimentally determined.

These activities are planned for physical deployment.

## 7. Conclusion

This step establishes the proposed environmental protection, installation and calibration requirements for the air-quality monitoring system. These measures will support reliable operation and measurement accuracy during future physical deployment.