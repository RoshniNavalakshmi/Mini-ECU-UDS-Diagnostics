
#include "health_monitor.h"
#include <iostream>

void HealthMonitor::monitorTemperature(float temperature)
{
    temperatureHistory.push_back(temperature);

    if (temperatureHistory.size() > 5)
        temperatureHistory.erase(temperatureHistory.begin());
}

void HealthMonitor::monitorVoltage(float voltage)
{
    voltageHistory.push_back(voltage);

    if (voltageHistory.size() > 5)
        voltageHistory.erase(voltageHistory.begin());
}

void HealthMonitor::predictFaults()

{
    std::cout << "\n--- Predictive Health Monitoring ---\n";

    if (temperatureHistory.size() >= 3)
    {
        int n = temperatureHistory.size();

        float increase =
            temperatureHistory[n - 1] - temperatureHistory[n - 3];

        if (increase >= 10.0)
            std::cout << "Warning: Rapid engine temperature increase detected!\n";
    }

    if (voltageHistory.size() >= 3)
    {
        int n = voltageHistory.size();

        float decrease =
            voltageHistory[n - 3] - voltageHistory[n - 1];

        if (decrease >= 1.0)
            std::cout << "Warning: Rapid battery voltage drop detected!\n";
    }
}

void HealthMonitor::checkSensorPlausibility(
    float temperature,
    float voltage,
    float speed)
{
    std::cout << "\n--- Sensor Plausibility Monitoring ---\n";

    if (temperature < -40.0 || temperature > 150.0)
        std::cout << "Sensor Fault: Implausible engine temperature reading!\n";

    if (voltage < 0.0 || voltage > 18.0)
        std::cout << "Sensor Fault: Implausible battery voltage reading!\n";

    if (speed < 0.0 || speed > 250.0)
        std::cout << "Sensor Fault: Implausible vehicle speed reading!\n";
}


void HealthMonitor::monitorIntermittentTemperature(float temperature)
{
    

    if (temperature > 110.0)
    {
        if (!temperatureFaultActive)
        {
            temperatureFaultOccurrences++;

            std::cout << "Intermittent Fault Detected!\n";
            std::cout << "Temperature Fault Occurrences: "
                      << temperatureFaultOccurrences << "\n";
        }

        temperatureFaultActive = true;
    }
    else
    {
        temperatureFaultActive = false;
    }
}


void HealthMonitor::classifyFaultSeverity(float temperature, float voltage)
{
    std::cout << "\n--- Fault Severity Classification ---\n";

    // Engine temperature severity
    if (temperature > 120.0)
    {
        std::cout << "HIGH: Critical engine temperature!\n";
    }
    else if (temperature > 110.0)
    {
        std::cout << "MEDIUM: Engine temperature is above normal!\n";
    }
    else if (temperature > 100.0)
    {
        std::cout << "LOW: Slightly elevated engine temperature.\n";
    }

    // Battery voltage severity
    if (voltage < 9.0)
    {
        std::cout << "HIGH: Critically low battery voltage!\n";
    }
    else if (voltage < 11.0)
    {
        std::cout << "MEDIUM: Battery voltage is low!\n";
    }
    else if (voltage < 12.0)
    {
        std::cout << "LOW: Battery voltage is slightly low.\n";
    }
}


