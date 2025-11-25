#pragma once
#include <cstdint>

class IEcuState
{
public:
    virtual ~IEcuState() = default;
    
    virtual float GetBatteryTemp() const = 0;
    virtual float GetBatteryVoltage() const = 0;
    virtual float GetVehicleSpeed() const = 0;
};
