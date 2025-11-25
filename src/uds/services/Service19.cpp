#include "Service19.h"

/**********************************
 * 0x19 – Read DTCs
 **********************************/
std::vector<uint8_t> Service19::execute(const std::vector<uint8_t>& req) {
    std::vector<uint8_t> response;

    // Read DTCs from the ECU
    auto snapshot = ecu.getDtcSnapshot();

    // Positive Response
    response.push_back(0x59); // Positive response for 0x19 service
    response.push_back(0x02); // Sub-function: Report DTC Snapshot
    // Append snapshot data (e.g., speed and voltage)
    uint16_t speedInt = static_cast<uint16_t>(snapshot.speed * 100); // Scale speed
    uint16_t voltageInt = static_cast<uint16_t>(snapshot.voltage * 10); // Scale voltage
    response.push_back(static_cast<uint8_t>((speedInt >> 8) & 0xFF));
    response.push_back(static_cast<uint8_t>(speedInt & 0xFF));
    response.push_back(static_cast<uint8_t>((voltageInt >> 8) & 0xFF));
    response.push_back(static_cast<uint8_t>(voltageInt & 0xFF));

    return response;
}

