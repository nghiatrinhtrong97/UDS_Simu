#pragma once
#include "domain/data_types/Definitions.h"
#include "domain/data_types/Dtc.h"
#include <mutex>
#include <atomic>

class MockECU {
public:
    void start();
    void stop();

    // ECU runtime variables
    float batteryTemp = 25.0f;
    float batteryVoltage = 380.0f;
    float speed = 0.0f;

    // DTC example storage
    DTC dtcOverTemp {0x123456};

    // Accessors
    float getTemp();
    float getVoltage();
    float getSpeed();

    bool isDtcConfirmed();
    MyDTCSnapshot getDtcSnapshot();
    void clearDtc();

private:
    void physicsLoop();
    int dtcOverTempDebounceCount = 0;

    std::atomic<bool> running {false};
    std::mutex dataMutex;
};
