#include "uds.h"

UDS::UDS(ECU& ecu) : ecu(ecu), currentSession(0x01)
{
}

bool UDS::controlDiagnosticSession(uint8_t subFunction)
{
    if (subFunction == 0x01 ||
        subFunction == 0x02 ||
        subFunction == 0x03)
    {
        currentSession = subFunction;
        return true;
    }

    return false;
}

uint8_t UDS::processRequest(uint8_t serviceID)
{
    if (serviceID == 0x10)
        return 0x50;

    if (serviceID == 0x22)
        return 0x62;

    if (serviceID == 0x19)
        return 0x59;

    if (serviceID == 0x14)
    return 0x54;

    return 0x7F;
}

bool UDS::readDataByIdentifier(
    uint16_t did,
    uint8_t responseData[4],
    uint8_t& responseLength)

{
    float value = 0;

    if (did == 0x1001)
        value = ecu.getEngineTemperature();
    else if (did == 0x1002)
        value = ecu.getBatteryVoltage();
    else if (did == 0x1003)
        value = ecu.getVehicleSpeed();
    else
        return false;

    // Convert the value into an integer scaled by 10
    uint16_t encodedValue =
        static_cast<uint16_t>(value * 10);

    responseData[0] = (encodedValue >> 8) & 0xFF;
    responseData[1] = encodedValue & 0xFF;

    responseLength = 2;

    return true;
}

bool UDS::readFirstDTC(uint8_t responseData[4])
{
    const auto& faults = ecu.getFaultCodes();

    if (faults.empty())
        return false;

    uint32_t code = faults[0].code;

    // Convert fault code into 3 bytes
    responseData[0] = (code >> 16) & 0xFF;
    responseData[1] = (code >> 8) & 0xFF;
    responseData[2] = code & 0xFF;

    // Simulated DTC status
    responseData[3] = faults[0].active ? 0x08 : 0x00;

    return true;
}

void UDS::clearDiagnosticInformation()
{
    ecu.clearFaultCodes();
}

bool UDS::readAllDTCs(std::vector<DTC>& dtcs)
{
    dtcs = ecu.getFaultCodes();

    return !dtcs.empty();
}