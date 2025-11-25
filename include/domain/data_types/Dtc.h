#pragma once
#include <cstdint>

/**
 * @brief Represents a snapshot of relevant ECU data recorded at the time of a fault.
 */
struct MyDTCSnapshot {
    float speed;
    float voltage;
    // Other relevant data like RPM, temperature, etc., can be added here.
};

/**
 * @brief Represents the UDS DTC Status Byte (as defined in ISO 14229-1).
 * This union allows for both byte-level access and easy manipulation of individual status bits.
 */
struct DTCStatus {
    union {
        uint8_t byte;
        struct {
            uint8_t testFailed : 1;                         // bit 0
            uint8_t testFailedThisOperationCycle : 1;       // bit 1
            uint8_t pendingDTC : 1;                         // bit 2
            uint8_t confirmedDTC : 1;                       // bit 3
            uint8_t testNotCompletedSinceLastClear : 1;     // bit 4
            uint8_t testFailedSinceLastClear : 1;           // bit 5
            uint8_t testNotCompletedThisOperationCycle : 1; // bit 6
            uint8_t warningIndicatorRequested : 1;          // bit 7
        } bits;
    };

    DTCStatus() : byte(0b01010000) {
        // Initialize with testNotCompletedSinceLastClear and testNotCompletedThisOperationCycle set to 1,
        // as per UDS standard for a new operation cycle after a clear.
    }
};

/**
 * @brief Represents a single, complete Diagnostic Trouble Code entry.
 */
struct DTC {
    uint32_t code;
    DTCStatus status;
    uint8_t occurrence_count;
    MyDTCSnapshot snapshot_data;

    DTC(uint32_t c) : code(c), status(), occurrence_count(0), snapshot_data{} {}
};
