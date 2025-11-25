#include "MockECU.h"
#include <thread>
#include <chrono>

void MockECU::start() {
    running = true;
    std::thread(&MockECU::physicsLoop, this).detach();
}

void MockECU::stop() {
    running = false;
}

float MockECU::getTemp() {
    std::lock_guard<std::mutex> lock(dataMutex);
    return batteryTemp;
}

float MockECU::getVoltage() {
    std::lock_guard<std::mutex> lock(dataMutex);
    return batteryVoltage;
}

float MockECU::getSpeed() {
    std::lock_guard<std::mutex> lock(dataMutex);
    return speed;
}

bool MockECU::isDtcConfirmed() {
    return dtcOverTemp.status.bits.confirmedDTC;
}

MyDTCSnapshot MockECU::getDtcSnapshot() {
    return dtcOverTemp.snapshot_data;
}

void MockECU::clearDtc() {
    dtcOverTemp.status.byte = 0b01010000; // Reset status to default
    dtcOverTemp.occurrence_count = 0;
    dtcOverTempDebounceCount = 0;
}

void MockECU::physicsLoop() {
    while (running) {
        {
            std::lock_guard<std::mutex> lock(dataMutex);

            // Simple physics change
            speed += 0.5f;
            if (speed > 120) speed = 0;

            batteryVoltage += (rand() % 5 - 2) * 0.1f;
            if (batteryVoltage < 350) batteryVoltage = 380;

            batteryTemp += (rand() % 5 - 2) * 0.5f;

            // DTC Logic
            if (batteryTemp > 70.0f) { // Increased threshold
                dtcOverTemp.status.bits.testFailed = 1;
                dtcOverTempDebounceCount++;
                if (dtcOverTempDebounceCount > 10) { // Increased debounce count
                    if (!dtcOverTemp.status.bits.confirmedDTC) {
                        dtcOverTemp.status.bits.confirmedDTC = 1;
                        dtcOverTemp.status.bits.pendingDTC = 1; // Mark as pending
                        dtcOverTemp.status.bits.testFailedSinceLastClear = 1;
                        dtcOverTemp.snapshot_data = {speed, batteryVoltage};
                        if(dtcOverTemp.occurrence_count < 0xFF) {
                           dtcOverTemp.occurrence_count++;
                        }
                    }
                    dtcOverTempDebounceCount = 0; // Reset after confirmation
                }
            } else {
                 if (dtcOverTemp.status.bits.testFailed) {
                    dtcOverTemp.status.bits.testFailed = 0;
                    dtcOverTempDebounceCount = 0;
                }
            }
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(500));
    }
}