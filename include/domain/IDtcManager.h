#pragma once
#include "data_types/Dtc.h"
#include <vector>
#include <cstdint>

/**
 * @brief Interface for a Diagnostic Trouble Code (DTC) Manager.
 * 
 * This interface defines the contract for managing the lifecycle of DTCs,
 * including fault detection reporting, status updates, and retrieval,
 * abstracting the underlying storage and judgment logic.
 */
class IDtcManager
{
public:
    virtual ~IDtcManager() = default;

    /**
     * @brief Called by other systems to report the result of a diagnostic test.
     * This is the main entry point for DTC judgment.
     * @param dtc_code The unique code of the DTC being reported.
     * @param test_passed True if the test passed, false if it failed.
     */
    virtual void reportTestResult(uint32_t dtc_code, bool test_passed) = 0;

    /**
     * @brief Signals the start of a new operation cycle (e.g., ignition on).
     * Used to update cycle-dependent DTC status bits.
     */
    virtual void onNewOperationCycle() = 0;
    
    /**
     * @brief Retrieves a list of DTCs that match a given status mask.
     * This is used by UDS Service 0x19 (ReadDTCInformation).
     * @param status_mask The status mask to filter DTCs by.
     * @return A vector of DTCs matching the mask.
     */
    virtual std::vector<DTC> getDTCsByStatusMask(uint8_t status_mask) const = 0;

    /**
     * @brief Clears all DTCs and their related information.
     * Used by UDS Service 0x14 (ClearDiagnosticInformation).
     */
    virtual void ClearAll() = 0;

    /**
     * @brief Retrieves all stored DTCs.
     * @return A constant reference to the internal list of all DTCs.
     */
    virtual const std::vector<DTC>& getAllDTCs() const = 0;
};
