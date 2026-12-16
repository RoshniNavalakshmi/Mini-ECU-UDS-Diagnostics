# Test Cases – Mini ECU with UDS Diagnostics

## 1. Testing Overview

The project was tested using simulated vehicle sensor values and diagnostic requests to verify ECU fault detection, CAN message communication, UDS services and health monitoring functionality.

## 2. Test Scenarios

| Test ID | Test Scenario | Input / Condition | Expected Result |
|---|---|---|---|
| TC01 | Normal sensor readings | 90°C, 12.5V, 60 km/h | Sensor values displayed |
| TC02 | High engine temperature | Temperature above 110°C | Engine temperature DTC detected |
| TC03 | Low battery voltage | Voltage below 11V | Battery voltage DTC detected |
| TC04 | Predictive temperature monitoring | Rapid temperature increase | Temperature warning generated |
| TC05 | Predictive voltage monitoring | Rapid voltage decrease | Battery voltage warning generated |
| TC06 | Sensor plausibility check | Values outside configured limits | Sensor fault warning generated |
| TC07 | Intermittent fault detection | Repeated temperature threshold crossings | Fault occurrences recorded |
| TC08 | Fault severity classification | Elevated temperature and low voltage | Severity level displayed |
| TC09 | Diagnostic session control | Supported and unsupported session requests | Positive or negative response displayed |
| TC10 | Read Data By Identifier | DID requests for sensor values | Corresponding sensor data returned |
| TC11 | Multiple DTC retrieval | Two stored fault codes | Both DTCs retrieved |
| TC12 | DTC status tracking | Sensor readings return to normal | Stored DTCs become inactive |
| TC13 | Clear diagnostic information | Clear DTC request | Stored DTC records removed |

## 3. Sample Test Results

### Scenario 1: Abnormal Sensor Readings

**Input:**
- Engine Temperature: 115°C
- Battery Voltage: 10.5V
- Vehicle Speed: 60 km/h

**Observed Result:**
- Engine temperature fault detected.
- Battery voltage fault detected.
- Predictive monitoring warnings generated.
- Fault severity classified.

### Scenario 2: Multiple DTC Retrieval

**Observed Result:**

| DTC | Description | Status |
|---|---|---|
| 0x0105 | Engine Temperature High | ACTIVE |
| 0x0102 | Battery Voltage Low | ACTIVE |

Both stored fault codes were successfully retrieved by the diagnostic tester.

### Scenario 3: Inactive DTC Status

**Input:**
- Engine Temperature: 90°C
- Battery Voltage: 12.5V
- Vehicle Speed: 60 km/h

**Observed Result:**

| DTC | Description | Status |
|---|---|---|
| 0x0105 | Engine Temperature High | INACTIVE |
| 0x0102 | Battery Voltage Low | INACTIVE |

Previously detected fault records remained stored but were marked inactive.

### Scenario 4: Clear Diagnostic Information

**Observed Result:**
- Clear diagnostic request processed.
- Stored DTC records removed.
- Remaining fault codes: 0.

## 4. Testing Conclusion

The simulated test scenarios demonstrate the implemented ECU monitoring, fault detection, diagnostic communication and DTC management functionality.

The results confirm that the software simulation can detect configured fault conditions, retrieve stored diagnostic information, track active and inactive fault states, and clear stored diagnostic records.

**Note:** These tests validate the implemented software simulation, not a physical vehicle ECU or production automotive communication system.