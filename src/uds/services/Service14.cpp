#include "Service14.h"



/**********************************
 * 0x14 – Clear DTC
 **********************************/
std::vector<uint8_t> Service14::execute(const std::vector<uint8_t>& /*req*/) {
    std::vector<uint8_t> response;

    // Clear DTCs in the ECU
    ecu.clearDtc();

    // Positive Response
    response.push_back(0x54); // Positive response for 0x14 service
    return response;
}