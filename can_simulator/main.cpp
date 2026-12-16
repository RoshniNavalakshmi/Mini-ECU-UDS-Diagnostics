#include "ecu/ecu.h"
#include "can_simulator/can_bus.h"
#include "diagnostic_tester/uds.h"
#include "health_monitor/health_monitor.h"

#include <iostream>
#include <iomanip>

int main()
{
    ECU ecu;
    UDS uds(ecu);
    CANBus bus;
    HealthMonitor healthMonitor;

    // Simulate vehicle sensor readings
    ecu.setSensorData(115.0, 10.5, 60.0);
    ecu.detectFaults();
    ecu.updateSensorData();

    // Simulate changing sensor readings
    healthMonitor.monitorTemperature(85.0);
    healthMonitor.monitorTemperature(90.0);
    healthMonitor.monitorTemperature(100.0);

    healthMonitor.monitorVoltage(12.5);
    healthMonitor.monitorVoltage(12.0);
    healthMonitor.monitorVoltage(10.8);

    // Analyse sensor trends
    healthMonitor.predictFaults();

    // Check sensor plausibility
    healthMonitor.checkSensorPlausibility(
    115.0,
    10.5,
    60.0
    );

    // Test intermittent temperature faults
    healthMonitor.monitorIntermittentTemperature(85.0);
    healthMonitor.monitorIntermittentTemperature(120.0);
    healthMonitor.monitorIntermittentTemperature(90.0);
    healthMonitor.monitorIntermittentTemperature(125.0);
    healthMonitor.monitorIntermittentTemperature(85.0);

    // Classify fault severity
    healthMonitor.classifyFaultSeverity(115.0, 10.5);


    // Test Diagnostic Session Control (UDS 0x10)

    uint8_t sessions[] = {
        0x01,  // Default Session
        0x02,  // Programming Session
        0x03,  // Extended Diagnostic Session
        0x04   // Unsupported Session
    };

    for (int i = 0; i < 4; i++)
    {
        CANMessage sessionRequest{};

        sessionRequest.id = 0x7DF;
        sessionRequest.length = 3;

        sessionRequest.data[0] = 0x02;
        sessionRequest.data[1] = 0x10;
        sessionRequest.data[2] = sessions[i];

        std::cout << "\n--- Tester: Diagnostic Session Request ---\n";

        bus.transmit(sessionRequest);

        CANMessage sessionReceived{};

        if (bus.receive(sessionReceived))
        {
            CANMessage sessionResponse{};

            sessionResponse.id = 0x7E8;

            bool accepted =
                uds.controlDiagnosticSession(sessionReceived.data[2]);

            if (accepted)
            {
                sessionResponse.length = 3;
                sessionResponse.data[0] = 0x02;
                sessionResponse.data[1] = 0x50;
                sessionResponse.data[2] = sessionReceived.data[2];

                std::cout << "Diagnostic Session Accepted: 0x"
                          << std::hex
                          << static_cast<int>(sessions[i])
                          << std::dec << "\n";
            }
            else
            {
                sessionResponse.length = 4;
                sessionResponse.data[0] = 0x03;
                sessionResponse.data[1] = 0x7F;
                sessionResponse.data[2] = 0x10;
                sessionResponse.data[3] = 0x12;

                std::cout << "Diagnostic Session Rejected!\n";
            }

            bus.transmit(sessionResponse);

            CANMessage sessionResult{};

            if (bus.receive(sessionResult))
            {
                if (sessionResult.data[1] == 0x50)
                    std::cout << "Positive Response Received!\n";

                else if (sessionResult.data[1] == 0x7F)
                    std::cout << "Negative Response Received: 0x12\n";
            }
        }
    }

    // Tester requests all sensor data using UDS 0x22

    std::cout << "\n--- UDS Read Data By Identifier ---\n";

    uint16_t didList[] = {
        0x1001,  // Engine Temperature
        0x1002,  // Battery Voltage
        0x1003   // Vehicle Speed
    };

    for (int j = 0; j < 3; j++)
    {
        CANMessage didRequest{};

        didRequest.id = 0x7DF;
        didRequest.length = 4;

        didRequest.data[0] = 0x03;
        didRequest.data[1] = 0x22;
        didRequest.data[2] = (didList[j] >> 8) & 0xFF;
        didRequest.data[3] = didList[j] & 0xFF;

        bus.transmit(didRequest);

        CANMessage didReceived{};

        if (bus.receive(didReceived))
        {
            uint8_t responseData[4]{};
            uint8_t responseLength = 0;

            uint16_t did =
                (didReceived.data[2] << 8) |
                didReceived.data[3];

            if (uds.readDataByIdentifier(
                    did, responseData, responseLength))
            {
                CANMessage didResponse{};

                didResponse.id = 0x7E8;
                didResponse.length = responseLength + 4;

                didResponse.data[0] = responseLength + 3;
                didResponse.data[1] = 0x62;
                didResponse.data[2] = didReceived.data[2];
                didResponse.data[3] = didReceived.data[3];

                for (int i = 0; i < responseLength; i++)
                    didResponse.data[4 + i] = responseData[i];

                bus.transmit(didResponse);

                CANMessage didResult{};

                if (bus.receive(didResult))
                {
                    int encodedValue =
                        (didResult.data[4] << 8) |
                        didResult.data[5];

                    float value = encodedValue / 10.0f;

                    if (did == 0x1001)
                        std::cout << "Engine Temperature: "
                                  << value << " C\n";

                    else if (did == 0x1002)
                        std::cout << "Battery Voltage: "
                                  << value << " V\n";

                    else if (did == 0x1003)
                        std::cout << "Vehicle Speed: "
                                  << value << " km/h\n";
                }
            }
            else
            {
                std::cout << "Unsupported DID!\n";
            }
        }
    }

    // Test: Return sensor readings to normal
    std::cout << "\n--- Testing Inactive DTC Status ---\n";

    ecu.setSensorData(90.0, 12.5, 60.0);
    ecu.detectFaults();


    // Tester requests Read DTC Information
    CANMessage request{};

    request.id = 0x7DF;
    request.length = 3;

    request.data[0] = 0x02;
    request.data[1] = 0x19;
    request.data[2] = 0x02;

    std::cout << "\n--- Tester: Read DTC Request ---\n";
    bus.transmit(request);

    CANMessage received{};

    if (bus.receive(received))
    {
        uint8_t serviceResponse =
        uds.processRequest(received.data[1]);
        
        if (serviceResponse == 0x59)
        {
            std::vector<DTC> dtcs;
             
            if (uds.readAllDTCs(dtcs))
            {
                std::cout << "\n--- ECU DTC Responses ---\n";

                for (const DTC& dtc : dtcs)
                {
                    CANMessage response{};

                    response.id = 0x7E8;
                    response.length = 8;

                    response.data[0] = 0x07;
                    response.data[1] = 0x59;
                    response.data[2] = 0x02;
                    response.data[3] = 0xFF;

                    response.data[4] = (dtc.code >> 16) & 0xFF;
                    response.data[5] = (dtc.code >> 8) & 0xFF;
                    response.data[6] = dtc.code & 0xFF;
                    response.data[7] = dtc.active ? 0x08 : 0x00;

                    bus.transmit(response);

                    CANMessage result{};

                    if (bus.receive(result))
                    {
                        std::cout << "\n--- Diagnostic Tester Result ---\n";

                        for (int i = 0; i < result.length; i++)
                        {
                            std::cout << "0x"
                                      << std::hex
                                      << std::uppercase
                                      << static_cast<int>(result.data[i])
                                      << " ";
                        }
                        std::cout << "DTC Code: 0x"
                                  << std::hex << std::uppercase
                                  << dtc.code << std::dec << "\n";

                        if (dtc.code == 0x0105)
                           std::cout << "Fault: Engine Temperature High\n";

                        else if (dtc.code == 0x0102)
                             std::cout << "Fault: Battery Voltage Low\n";

                        std::cout << "DTC Status: "
                                  << (dtc.active ? "ACTIVE" : "INACTIVE")
                                  << "\n";
   
                    }
                }

                
                
                std::cout << "\nTotal DTCs Retrieved: "
                      << dtcs.size() << "\n";
            }
            
            else
            
            {
                std::cout << "No stored fault codes found!\n";
            }
        }
    }
   


    // Tester requests Clear Diagnostic Information
    CANMessage clearRequest{};

    clearRequest.id = 0x7DF;
    clearRequest.length = 5;

    clearRequest.data[0] = 0x04;
    clearRequest.data[1] = 0x14;
    clearRequest.data[2] = 0xFF;
    clearRequest.data[3] = 0xFF;
    clearRequest.data[4] = 0xFF;

    std::cout << "\n--- Tester: Clear DTC Request ---\n";
    bus.transmit(clearRequest);

    if (bus.receive(received))
    {
        uint8_t clearResponse =
            uds.processRequest(received.data[1]);

        CANMessage ecuResponse{};

        ecuResponse.id = 0x7E8;

        if (clearResponse == 0x54)
        {
            uds.clearDiagnosticInformation();

            ecuResponse.length = 2;
            ecuResponse.data[0] = 0x01;
            ecuResponse.data[1] = 0x54;
        }

        std::cout << "\n--- ECU Clear DTC Response ---\n";
        bus.transmit(ecuResponse);

        CANMessage clearResult{};

        if (bus.receive(clearResult))
        {
            std::cout << "\n--- Clear Diagnostic Result ---\n";

            if (clearResult.data[1] == 0x54)
                std::cout << "DTCs cleared successfully!\n";

            std::cout << "Remaining Fault Codes: "
                      << ecu.getFaultCodes().size() << "\n";
        }
    }

    return 0;
}


