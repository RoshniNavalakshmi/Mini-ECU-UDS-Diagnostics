#ifndef HEALTH_MONITOR_H
#define HEALTH_MONITOR_H

#include <vector>

class HealthMonitor
{
private:
    std::vector<float> temperatureHistory;
    std::vector<float> voltageHistory;
    bool temperatureFaultActive = false;
    int temperatureFaultOccurrences = 0;

public:
    void monitorTemperature(float temperature);
    void monitorVoltage(float voltage);
    void monitorIntermittentTemperature(float temperature);
    void classifyFaultSeverity(float temperature, float voltage);

    void predictFaults();

    void checkSensorPlausibility(
        float temperature,
        float voltage,
        float speed
    );
};

#endif