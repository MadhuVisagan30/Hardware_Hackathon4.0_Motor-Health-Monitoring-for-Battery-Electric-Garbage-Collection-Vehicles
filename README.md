# Hardware_Hackathon4.0_Motor-Health-Monitoring-for-Battery-Electric-Garbage-Collection-Vehicles
## Problem Statement

Battery-electric municipal garbage collection vehicles play an important role in maintaining urban sanitation. However, continuous operation, varying loads and demanding working conditions can affect motor performance and reliability. Undetected abnormalities such as excessive heating, unusual vibrations, abnormal sound patterns and changes in current consumption may eventually lead to equipment failure and unexpected vehicle downtime.

Conventional maintenance practices often depend on periodic inspections or identifying problems after noticeable performance changes. This creates a need for an affordable system that can continuously monitor motor operating conditions and support early fault identification.

## Our Solution

We developed an **IoT-Based Motor Health Monitoring System for Battery-Electric Municipal Garbage Trucks**. The system is designed to monitor multiple motor operating parameters, identify abnormal behaviour and provide accessible monitoring information through wireless connectivity.

To demonstrate the concept, we developed a scaled-down three-wheeler electric vehicle prototype representing a municipal garbage collection vehicle.

## Hardware Development

Our prototype integrates the following components:

- **ESP32-S3:** Main controller for sensor data acquisition, processing and wireless communication.
- **ACS712 Current Sensor:** Monitors motor current consumption.
- **DS18B20 Temperature Sensor:** Measures motor operating temperature.
- **MPU6050:** Captures vibration and motion-related measurements.
- **Acoustic Sensor:** Monitors changes in motor sound patterns.

A custom PCB was designed using **KiCad 10.0** to provide an organised hardware platform for controller interfacing, sensor connections, power distribution and signal routing.

The three-wheeler prototype has a 230 mm chassis, fabricated using laser-cut components, with a BO motor serving as the drive motor.

## Working Principle

The sensors collect information about the motor's operating conditions, which is acquired by the ESP32-S3. The controller processes the readings and evaluates changes in current, temperature, vibration and acoustic behaviour.

Using a multi-parameter monitoring approach, the system aims to identify abnormal operating patterns and provide early warnings when readings deviate from established normal operating conditions.

Wi-Fi connectivity enables sensor information to be transmitted to a laptop or mobile device for remote monitoring, while the onboard display provides local access to the readings.

## Innovation and Impact

The key idea is to move beyond monitoring a single motor parameter and combine multiple sensor inputs to obtain a more comprehensive picture of motor health.

The proposed system aims to:

- Identify potential motor abnormalities at an early stage.
- Support condition-based and predictive maintenance.
- Reduce dependence on reactive maintenance practices.
- Help maintenance teams prioritise vehicle inspections.
- Minimise unexpected downtime in municipal garbage collection operations.

## Future Scope

The prototype provides a foundation for further development and testing. Future improvements can include advanced fault classification algorithms, historical data analysis, fleet-level monitoring and deployment in full-scale battery-electric municipal garbage collection vehicles.
