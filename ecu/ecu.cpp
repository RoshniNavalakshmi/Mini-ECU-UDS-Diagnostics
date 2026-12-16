#include "ecu.h"
#include <iostream>

ECU::ECU()
{
    engineTemperature = 85.0;
    batteryVoltage = 12.5;
    vehicleSpeed = 0.0;
}

void ECU::updateSensorData()
{
    std::cout << "\n--- ECU Sensor Data ---\n";

    std::cout << "Engine Temperature: "
              << engineTemperature << " C\n";

    std::cout << "Battery Voltage: "
              << batteryVoltage << " V\n";

    std::cout << "Vehicle Speed: "
              << vehicleSpeed << " km/h\n";
}

void ECU::setSensorData(float temperature, float voltage, float speed)
{
    engineTemperature = temperature;
    batteryVoltage = voltage;
    vehicleSpeed = speed;
}

float ECU::getEngineTemperature() const
{
    return engineTemperature;
}

float ECU::getBatteryVoltage() const
{
    return batteryVoltage;
}

float ECU::getVehicleSpeed() const
{
    return vehicleSpeed;
}

void ECU::detectFaults()
{
    for (auto& fault : faultCodes)
        fault.active = false;

    if (engineTemperature > 110.0)
    {
        bool found = false;

        for (auto& fault : faultCodes)
        {
            if (fault.code == 0x0105)
            {
                fault.active = true;
                found = true;
                break;
            }
        }

        if (!found)
            faultCodes.push_back({0x0105, true});
    }

    if (batteryVoltage < 11.0)
    {
        bool found = false;

        for (auto& fault : faultCodes)
        {
            if (fault.code == 0x0102)
            {
                fault.active = true;
                found = true;
                break;
            }
        }

        if (!found)
            faultCodes.push_back({0x0102, true});
    }
}

const std::vector<DTC>& ECU::getFaultCodes() const
{
    return faultCodes;
}

void ECU::clearFaultCodes()
{
    faultCodes.clear();
}