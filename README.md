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

# Hardware_Hackathon4.0_Motor-Health-Monitoring-for-Battery-Electric-Garbage-Collection-Vehicles

## Repository Structure

The repository contains the hardware design files, embedded software, PCB design files and mechanical CAD models developed for the Motor Health Monitoring System.

### 1. Mechanical CAD Design Files

The complete mechanical design files of the three-wheeler electric vehicle prototype are available in the [`CAD_files`](./CAD_files/) directory.

| File | Description |
|---|---|
| [ATTACHMENTS.dxf](./CAD_files/ATTACHMENTS.dxf) | Mechanical attachment designs |
| [BACK_SIDE.dxf](./CAD_files/BACK_SIDE.dxf) | Rear-side panel design |
| [BOTTOM_CHASIS.dxf](./CAD_files/BOTTOM_CHASIS.dxf) | Bottom chassis design |
| [CAREER_BACK.dxf](./CAD_files/CAREER_BACK.dxf) | Rear carrier design |
| [FRONT_NEW.dxf](./CAD_files/FRONT_NEW.dxf) | Front panel design |
| [MOODI.dxf](./CAD_files/MOODI.dxf) | Body cover design |
| [PANI_KARADIGAL.step](./CAD_files/PANI_KARADIGAL.step) | 3D mechanical model |
| [SIDE_1_NEW.dxf](./CAD_files/SIDE_1_NEW.dxf) | Side panel 1 design |
| [SIDE_2_NEW.dxf](./CAD_files/SIDE_2_NEW.dxf) | Side panel 2 design |
| [TOP_DRIVER_CABIN.dxf](./CAD_files/TOP_DRIVER_CABIN.dxf) | Driver cabin top design |

### 2. Embedded Software

The [`CODE`](./CODE/) directory contains the embedded software developed for the ESP32-S3 microcontroller.

It includes the firmware responsible for:
- Sensor data acquisition.
- Motor current and temperature monitoring.
- Vibration and acoustic data collection.
- Sensor data processing.
- Wireless communication and remote monitoring.

### 3. PCB Design Files

The [`PCB_FILES`](./PCB_FILES/) directory contains the PCB design files developed using **KiCad 10.0**.

- [PCB Design Files (ZIP)](./PCB_FILES/pcb_files.zip)

These files contain the custom PCB design developed for sensor interfacing, controller connections, power distribution and signal routing.

### 4. Project Documentation

- [README.md](./README.md) – Project overview, hardware architecture, working principle, innovation and future scope.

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
