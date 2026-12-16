# Mini ECU with UDS Diagnostics and Predictive Health Monitoring

## Project Overview

This project implements a software-based simulation of an Electronic Control Unit (ECU) with CAN communication, Unified Diagnostic Services (UDS), and intelligent health monitoring.

The system simulates vehicle sensor readings, detects abnormal operating conditions, monitors potential faults, and allows a diagnostic tester to communicate with the ECU through a virtual CAN bus.

It also supports Diagnostic Trouble Code (DTC) retrieval, status tracking, and clearing of stored fault codes.

## Objectives

- Simulate an automotive Electronic Control Unit (ECU).
- Implement a virtual CAN communication mechanism.
- Develop basic UDS diagnostic services.
- Monitor engine temperature, battery voltage, and vehicle speed.
- Detect and classify vehicle faults.
- Implement rule-based predictive health monitoring.
- Retrieve multiple DTCs and track their active/inactive status.

## Technologies Used

| Technology | Purpose |
|---|---|
| C++ | Core application development |
| C++ STL | Data structures and collections |
| CAN Simulation | Virtual ECU communication |
| UDS | Diagnostic service simulation |
| VS Code | Development environment |
| GCC / G++ | Compilation |

## System Architecture

The project consists of five main modules:

1. **ECU Module**
   - Simulates vehicle sensor readings.
   - Detects engine temperature and battery voltage faults.
   - Stores DTCs and tracks their status.

2. **CAN Bus Simulator**
   - Simulates message transmission and reception.
   - Uses a message queue for communication between the tester and ECU.
   - Uses simulated CAN identifiers for tester and ECU messages.

3. **UDS Diagnostic Module**
   - Implements selected diagnostic services.
   - Handles diagnostic session requests.
   - Supports reading sensor values through Data Identifiers.
   - Retrieves multiple DTCs and clears diagnostic information.

4. **Health Monitoring Module**
   - Monitors temperature and voltage trends.
   - Detects intermittent faults.
   - Checks sensor plausibility.
   - Classifies fault severity.

5. **Diagnostic Tester**
   - Sends diagnostic requests.
   - Receives ECU responses.
   - Displays sensor values, fault codes, descriptions, and statuses.

## Implemented Features

### 1. ECU Sensor Simulation

Simulates the following vehicle parameters:

- Engine Temperature
- Battery Voltage
- Vehicle Speed

### 2. CAN Bus Communication

Implements a virtual CAN message queue for communication between the diagnostic tester and ECU.

### 3. UDS Diagnostic Services

Selected UDS services implemented:

| Service ID | Diagnostic Service |
|---|---|
| 0x10 | Diagnostic Session Control |
| 0x22 | Read Data By Identifier |
| 0x19 | Read DTC Information |
| 0x14 | Clear Diagnostic Information |

### 4. Predictive Health Monitoring

Uses rule-based trend analysis to identify:

- Rapid engine temperature increases.
- Rapid battery voltage drops.

### 5. Sensor Plausibility Monitoring

Checks whether sensor readings fall within configured software limits.

### 6. Intermittent Fault Detection

Monitors repeated temperature fault occurrences and detects transitions into a fault condition.

### 7. Fault Severity Classification

Classifies detected temperature and battery voltage conditions into LOW, MEDIUM, and HIGH severity levels using configurable thresholds.

### 8. Multiple DTC Retrieval

Allows the diagnostic tester to retrieve multiple stored fault codes instead of retrieving only the first fault.

### 9. DTC Status Tracking

Tracks whether a stored fault is currently active or inactive.

- **ACTIVE:** The fault condition is currently detected.
- **INACTIVE:** The fault was previously detected but its condition is no longer present.

Previously detected DTC records remain stored until diagnostic information is cleared.

### 10. Clear Diagnostic Information

Allows the diagnostic tester to request clearing of stored fault codes.

## Example Test Scenario

The following simulated sensor readings are used to demonstrate fault detection:

| Parameter | Initial Value |
|---|---:|
| Engine Temperature | 115°C |
| Battery Voltage | 10.5V |
| Vehicle Speed | 60 km/h |

The ECU detects two faults:

| DTC | Fault Description |
|---|---|
| 0x0105 | Engine Temperature High |
| 0x0102 | Battery Voltage Low |

When sensor readings return to normal:

- Engine Temperature: 90°C
- Battery Voltage: 12.5V
- Vehicle Speed: 60 km/h

Both previously stored DTCs change to INACTIVE status while remaining retrievable.

## Project Structure

```text
Mini-ECU-UDS-Diagnostics/
│
├── ecu/
│   ├── ecu.h
│   └── ecu.cpp
│
├── can_simulator/
│   ├── can_bus.h
│   ├── can_bus.cpp
│   └── main.cpp
│
├── diagnostic_tester/
│   ├── uds.h
│   └── uds.cpp
│
├── health_monitor/
│   ├── health_monitor.h
│   └── health_monitor.cpp
│
├── include/
├── tests/
├── docs/
│
├── README.md
└── ecu_simulator.exe
```

## How to Run the Project

### Prerequisites

- Visual Studio Code
- GCC / G++ compiler
- C++17 support

### Step 1: Clone the Repository

```bash
git clone YOUR_GITHUB_REPOSITORY_URL
```

### Step 2: Navigate to the Project Directory

```bash
cd Mini-ECU-UDS-Diagnostics
```

### Step 3: Compile the Project

```bash
g++ -std=c++17 -pthread -I. can_simulator/main.cpp ecu/ecu.cpp can_simulator/can_bus.cpp diagnostic_tester/uds.cpp diagnostic_tester/uds.cpp health_monitor/health_monitor.cpp -o ecu_simulator.exe
```

### Step 4: Run the Executable

On Windows PowerShell:

```powershell
.\ecu_simulator.exe
```

## Testing and Validation

The project has been tested through simulated scenarios covering:

- Normal and abnormal sensor readings.
- Engine temperature and battery voltage fault detection.
- Predictive trend warnings.
- Sensor plausibility checks.
- Intermittent fault detection.
- Fault severity classification.
- Diagnostic session acceptance and rejection.
- Reading multiple sensor DIDs.
- Retrieving multiple DTCs.
- Active and inactive DTC status tracking.
- Clearing stored diagnostic information.

## Limitations

- This is a software-based simulation and does not use a physical ECU or vehicle sensors.
- CAN communication is simulated using a C++ message queue.
- Complete CAN hardware communication and arbitration are not implemented.
- UDS implements selected services inspired by ISO 14229 and is not fully ISO 14229 compliant.
- ISO-TP multi-frame communication is not implemented.
- Predictive health monitoring uses rule-based logic rather than a trained machine learning model.
- Fault codes and sensor thresholds are illustrative values for simulation.

## Future Enhancements

- Integration with physical microcontrollers such as STM32.
- Communication with real CAN hardware.
- Integration of actual vehicle sensor inputs.
- Advanced predictive maintenance algorithms.
- Graphical diagnostic monitoring interface.

## Learning Outcomes

Through this project, I gained practical experience in:

- C++ programming and object-oriented design.
- Automotive ECU architecture concepts.
- CAN communication fundamentals.
- UDS diagnostic service concepts.
- DTC management and fault monitoring.
- Rule-based predictive health monitoring.
- Modular software development and debugging.

---

**Project Type:** Automotive Embedded Systems Simulation  
**Domain:** Automotive Electronics | ECU Diagnostics | Vehicle Health Monitoring  
**Language:** C++17

## Project Output Screenshots

### 1. ECU Sensor Monitoring and Predictive Health Warnings

![Sensor Monitoring](docs/outputs/01_sensor_monitoring.png)

### 2. UDS Diagnostic Sessions and DID Reading

![Diagnostic Sessions](docs/outputs/02_diagnostic_sessions.png)

### 3. Multiple DTC Retrieval

![Multiple DTC Retrieval](docs/outputs/03_multiple_dtc_retrieval.png)

### 4. DTC Status Tracking and Clearing

![DTC Status Tracking](docs/outputs/04_dtc_status_tracking.png)