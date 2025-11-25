#pragma once

#include "domain/IDtcManager.h"
#include <string>
#include <vector>
#include <map>

// Forward-declare MockECU to avoid circular dependencies
class MockECU;

/**
 * @brief Manages the lifecycle of Diagnostic Trouble Codes (DTCs).
 *
 * This class implements the logic for DTC judgment (debouncing, confirmation),
 * status updates, and simulates storing/loading from Non-Volatile Memory (NVM)
 * by using a JSON file.
 */
class DtcManager : public IDtcManager {
public:
    /**
     * @brief Constructs the DtcManager and loads DTCs from NVM simulation file.
     */
    DtcManager();

    /**
     * @brief Destructs the DtcManager and saves DTCs to the NVM simulation file.
     */
    ~DtcManager() override;

    // --- IDtcManager Interface Implementation ---
    void reportTestResult(uint32_t dtc_code, bool test_passed) override;
    void onNewOperationCycle() override;
    std::vector<DTC> getDTCsByStatusMask(uint8_t status_mask) const override;
    void ClearAll() override;
    const std::vector<DTC>& getAllDTCs() const override;

    /**
     * @brief Sets a pointer to the ECU instance.
     * Required for the DtcManager to be able to fetch snapshot data when a fault occurs.
     * @param ecu Pointer to the MockECU instance.
     */
    void setEcu(MockECU* ecu);

private:
    // Using a map allows for efficient lookup of DTCs by their code.
    std::map<uint32_t, DTC> dtc_map_;
    
    // Path to the file used to simulate Non-Volatile Memory.
    const std::string nvm_file_path_ = "dtc_storage.json";

    // Pointer to the ECU, used to grab snapshot data.
    MockECU* ecu_ptr_;

    /**
     * @brief Loads the DTC list from the NVM simulation file (dtc_storage.json).
     */
    void loadFromNVM();

    /**
     * @brief Saves the current DTC list to the NVM simulation file.
     */
    void saveToNVM() const;
};
