# System Architecture – Mini ECU with UDS Diagnostics

## 1. Architecture Overview

The project follows a modular architecture consisting of five major components:

1. ECU Module
2. CAN Bus Simulator
3. UDS Diagnostic Module
4. Health Monitoring Module
5. Diagnostic Tester

Each module performs a specific function and works together to simulate an automotive diagnostic system.

## 2. System Architecture Diagram

```mermaid
flowchart TD
    A[Vehicle Sensor Simulation]
    B[ECU Module]
    C[Health Monitoring Module]
    D[CAN Bus Simulator]
    E[UDS Diagnostic Module]
    F[Diagnostic Tester]

    A --> B
    B --> C
    B <--> D
    D <--> E
    E <--> F

    C --> B
```

## 3. Module Description

### ECU Module
- Maintains simulated engine temperature, battery voltage and vehicle speed.
- Detects abnormal sensor conditions.
- Stores Diagnostic Trouble Codes.
- Tracks active and inactive fault status.

### CAN Bus Simulator
- Provides virtual message transmission and reception.
- Uses a message queue to transfer CAN messages.
- Simulates communication between the tester and ECU.

### UDS Diagnostic Module
- Handles selected diagnostic service requests.
- Supports diagnostic session control.
- Reads sensor data using Data Identifiers.
- Retrieves multiple DTCs.
- Clears stored diagnostic information.

### Health Monitoring Module
- Analyses temperature and voltage trends.
- Detects intermittent faults.
- Performs sensor plausibility checks.
- Classifies fault severity.

### Diagnostic Tester
- Sends diagnostic requests.
- Receives ECU responses.
- Displays sensor information and diagnostic results.
- Displays DTC descriptions and statuses.

## 4. Communication Workflow

1. Simulated sensor values are provided to the ECU.
2. The ECU monitors sensor readings and detects faults.
3. The Health Monitoring Module analyses sensor trends and fault conditions.
4. The Diagnostic Tester sends requests through the simulated CAN Bus.
5. The UDS module processes diagnostic requests.
6. The ECU provides the requested diagnostic information.
7. The tester displays sensor readings, DTCs and their statuses.

## 5. Communication Details

| Component | Responsibility |
|---|---|
| ECU | Sensor monitoring and fault detection |
| CAN Bus | Virtual message transfer |
| UDS | Diagnostic request processing |
| Health Monitor | Fault and trend analysis |
| Tester | Diagnostic requests and result display |

## 6. Architecture Scope

This architecture represents a software-based automotive diagnostic simulation. CAN communication is implemented using a software message queue, and selected UDS services are simulated. It does not represent a complete hardware-based automotive communication implementation.