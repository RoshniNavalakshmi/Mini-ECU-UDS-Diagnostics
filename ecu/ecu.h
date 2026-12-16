#ifndef ECU_H
#define ECU_H

#include <cstdint>
#include <vector>

struct DTC
{
    uint32_t code;
    bool active;
};

class ECU
{
private:
    float engineTemperature;
    float batteryVoltage;
    float vehicleSpeed;

    std::vector<DTC> faultCodes;

public:
    ECU();

    void updateSensorData();
    void setSensorData(float temperature, float voltage, float speed);

    float getEngineTemperature() const;
    float getBatteryVoltage() const;
    float getVehicleSpeed() const;

    void detectFaults();

    const std::vector<DTC>& getFaultCodes() const;
    void clearFaultCodes();
};

#endif